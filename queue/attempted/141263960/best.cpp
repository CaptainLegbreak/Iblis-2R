// sljit's sljit generate_code for x86-64 (sljitNativeX86_common.c 8.4x, BSD licence): the second pass that copies the
// buffered machine code into executable memory, places labels, jumps and constants, and patches jump targets.

typedef unsigned char sljit_u8;
typedef int sljit_s32;
typedef long long sljit_sw;
typedef unsigned long long sljit_uw;

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct SljitLabel_141263960
{
    SljitLabel_141263960* next;             // 0x00
    sljit_uw addr;                          // 0x08
    sljit_uw size;                          // 0x10
};

struct SljitJump_141263960
{
    SljitJump_141263960* next;              // 0x00
    sljit_uw addr;                          // 0x08
    sljit_sw flags;                         // 0x10
    union {
        sljit_uw target;
        SljitLabel_141263960* label;
    } u;                                    // 0x18
};

struct SljitConst_141263960
{
    SljitConst_141263960* next;             // 0x00
    sljit_uw addr;                          // 0x08
};

struct SljitFragment_141263960
{
    SljitFragment_141263960* next;          // 0x00
    sljit_uw used_size;                     // 0x08
    sljit_u8 memory[1];                     // 0x10
};

struct SljitCompiler_141263960
{
    sljit_s32 error;                        // 0x00
    char pad04[0x08 - 0x04];
    SljitLabel_141263960* labels;           // 0x08
    SljitJump_141263960* jumps;             // 0x10
    SljitConst_141263960* consts;           // 0x18
    char pad20[0x40 - 0x20];
    SljitFragment_141263960* buf;           // 0x40
    char pad48[0x68 - 0x48];
    sljit_uw size;                          // 0x68
    sljit_sw executable_offset;             // 0x70
    sljit_uw executable_size;               // 0x78
};

void* sub_0000000141263200(sljit_uw nSize);   // 0x0000000141263200
sljit_u8* sub_00000001412637F0(SljitJump_141263960* jump, sljit_u8* code_ptr, sljit_u8* code, sljit_s32 type);   // 0x00000001412637F0
unsigned char sub_0000000141263740(int nFormat);   // 0x0000000141263740

#define SLJIT_ERR_COMPILED          1
#define SLJIT_ERR_EX_ALLOC_FAILED   3
#define SLJIT_REWRITABLE_JUMP       0x1000
#define SLJIT_JUMP                  24
#define SLJIT_FAST_CALL             25
#define JUMP_LABEL                  0x1
#define PATCH_MB                    0x4
#define PATCH_MW                    0x8
#define PATCH_MD                    0x10
#define REX_W                       0x48
#define REX_B                       0x41
#define MOV_r_i32                   0xb8
#define GROUP_FF                    0xff
#define MOD_REG                     0xc0
#define CALL_rm                     (2 << 3)
#define JMP_rm                      (4 << 3)

static __forceinline void reverse_buf(SljitCompiler_141263960* compiler)
{
    SljitFragment_141263960* buf = compiler->buf;
    SljitFragment_141263960* prev = 0;
    SljitFragment_141263960* tmp;

    do {
        tmp = buf->next;
        buf->next = prev;
        prev = buf;
        buf = tmp;
    } while (buf != 0);

    compiler->buf = prev;
}

static __forceinline sljit_u8* generate_far_jump_code(SljitJump_141263960* jump, sljit_u8* code_ptr, sljit_s32 type)
{
    if (type < SLJIT_JUMP) {
        // Invert type.
        *code_ptr++ = sub_0000000141263740(type ^ 0x1) - 0x10;
        *code_ptr++ = 10 + 3;
    }

    *code_ptr++ = REX_W | REX_B;
    *code_ptr++ = MOV_r_i32 + 1;
    jump->addr = (sljit_uw)code_ptr;

    if (jump->flags & JUMP_LABEL)
        jump->flags |= PATCH_MD;
    else
        *(sljit_sw*)code_ptr = jump->u.target;

    code_ptr += sizeof(sljit_sw);
    *code_ptr++ = REX_B;
    *code_ptr++ = GROUP_FF;
    *code_ptr++ = (type >= SLJIT_FAST_CALL) ? (MOD_REG | CALL_rm | 1) : (MOD_REG | JMP_rm | 1);

    return code_ptr;
}

// 0x0000000141263960
void* sub_0000000141263960(SljitCompiler_141263960* compiler)
{
    SljitFragment_141263960* buf;
    sljit_u8* code;
    sljit_u8* code_ptr;
    sljit_u8* buf_ptr;
    sljit_u8* buf_end;
    sljit_u8 len;

    SljitLabel_141263960* label;
    SljitJump_141263960* jump;
    SljitConst_141263960* const_;

    if (compiler->error)
        return 0;
    reverse_buf(compiler);

    // Second code generation pass.
    code = (sljit_u8*)sub_0000000141263200(compiler->size);
    if (!code) {
        compiler->error = SLJIT_ERR_EX_ALLOC_FAILED;
        return 0;
    }
    buf = compiler->buf;

    code_ptr = code;
    label = compiler->labels;
    jump = compiler->jumps;
    const_ = compiler->consts;

    do {
        buf_ptr = buf->memory;
        buf_end = buf_ptr + buf->used_size;
        do {
            len = *buf_ptr++;
            if (len > 0) {
                // The code is already generated.
                memcpy(code_ptr, buf_ptr, len);
                code_ptr += len;
                buf_ptr += len;
            }
            else {
                if (*buf_ptr >= 2) {
                    jump->addr = (sljit_uw)code_ptr;
                    if (!(jump->flags & SLJIT_REWRITABLE_JUMP))
                        code_ptr = sub_00000001412637F0(jump, code_ptr, code, *buf_ptr - 2);
                    else
                        code_ptr = generate_far_jump_code(jump, code_ptr, *buf_ptr - 2);
                    jump = jump->next;
                }
                else if (*buf_ptr == 0) {
                    label->addr = (sljit_uw)code_ptr;
                    label->size = code_ptr - code;
                    label = label->next;
                }
                else {
                    const_->addr = ((sljit_uw)code_ptr) - sizeof(sljit_sw);
                    const_ = const_->next;
                }
                buf_ptr++;
            }
        } while (buf_ptr < buf_end);
        buf = buf->next;
    } while (buf);

    jump = compiler->jumps;
    while (jump) {
        if (jump->flags & PATCH_MB) {
            *(sljit_u8*)jump->addr = (sljit_u8)(jump->u.label->addr - (jump->addr + sizeof(char)));
        } else if (jump->flags & PATCH_MW) {
            if (jump->flags & JUMP_LABEL)
                *(sljit_s32*)jump->addr = (sljit_s32)(jump->u.label->addr - (jump->addr + sizeof(sljit_s32)));
            else
                *(sljit_s32*)jump->addr = (sljit_s32)(jump->u.target - (jump->addr + sizeof(sljit_s32)));
        }
        else if (jump->flags & PATCH_MD)
            *(sljit_sw*)jump->addr = jump->u.label->addr;

        jump = jump->next;
    }

    // Maybe we waste some space because of short jumps.
    compiler->error = SLJIT_ERR_COMPILED;
    compiler->executable_offset = 0;
    compiler->executable_size = code_ptr - code;
    return (void*)code;
}
