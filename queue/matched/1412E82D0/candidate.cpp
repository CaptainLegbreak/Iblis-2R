
// 0x1412E8220's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1412E8220 { namespace {
// Maps a format index to its packed type code; unknown indices give 0.
// 0x00000001412E8220
__declspec(noinline) unsigned char sub_00000001412E8220(int nFormat)
{
    switch (nFormat)
    {
    case 0:
    case 16:
        return 0x84;
    case 1:
    case 17:
        return 0x85;
    case 2:
    case 18:
        return 0x82;
    case 3:
    case 19:
        return 0x83;
    case 4:
    case 20:
        return 0x87;
    case 5:
    case 21:
        return 0x86;
    case 6:
        return 0x8c;
    case 7:
        return 0x8d;
    case 8:
        return 0x8f;
    case 9:
        return 0x8e;
    case 10:
    case 12:
        return 0x80;
    case 11:
    case 13:
        return 0x81;
    case 22:
        return 0x8a;
    case 23:
        return 0x8b;
    default:
        return 0;
    }
}
} }
// sljit's x86-64 generate_near_jump_code (PCRE 8.3x/8.4x bundle, BSD licence): writes a jump or call during code
// generation, short (rel8) or near (rel32), or the far form through TMP_REG3 (generate_far_jump_code, inlined here)
// when the target is out of 32-bit range; get_jump_code is 0x1412E8220.

typedef int sljit_si;
typedef long long sljit_sw;
typedef unsigned char sljit_ub;
typedef signed char sljit_sb;

struct Compiler_1412E8730
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
    char pad70[0x80 - 0x70];
    int nMode32;                            // 0x80
};

struct Pool_1412E8080;
void* sub_00000001412E8080(Pool_1412E8080* pPool, unsigned long long nSize);   // 0x00000001412E8080
int sub_00000001412E8730(Compiler_1412E8730* pCompiler, int nReg, long long nImm);   // 0x00000001412E8730
int sub_00000001412E8CF0(Compiler_1412E8730* pCompiler, unsigned char nRex, unsigned char nOpcode, long long nImm);   // 0x00000001412E8CF0
sljit_ub* sub_00000001412E8D80(Compiler_1412E8730* compiler, sljit_si size, sljit_si a, sljit_sw imma, sljit_si b, sljit_sw immb);   // 0x00000001412E8D80


#define SLJIT_UNUSED        0
#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_SP            (SLJIT_NUMBER_OF_REGISTERS + 1)
#define TMP_REG1            (SLJIT_NUMBER_OF_REGISTERS + 2)
#define TMP_REG2            (SLJIT_NUMBER_OF_REGISTERS + 3)
#define SLJIT_MEM           0x80
#define SLJIT_IMM           0x40
#define REG_MASK            0x3f
#define OFFS_REG(reg)       (((reg) >> 8) & REG_MASK)
#define OFFS_REG_MASK       (REG_MASK << 8)
#define TO_OFFS_REG(reg)    ((reg) << 8)

 /* sljit's Win64 register maps (sljitNativeX86_64.c / sljitNativeX86_common.c) */
static const sljit_ub reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};
static const sljit_ub reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 2, 3, 4, 5, 5, 6, 7, 7, 6, 3, 4, 0, 1
};

#define REX_B               0x41
#define HALFWORD_MAX        0x7fffffffll
#define HALFWORD_MIN        -0x80000000ll
#define NOT_HALFWORD(x)     ((x) > HALFWORD_MAX || (x) < HALFWORD_MIN)
#define FAST_IS_REG(reg)    ((reg) <= REG_MASK)
#define MOV_r_rm            0x8b
#define MOV_rm_r            0x89
#define MOV_rm_i32          0xc7
#define MOV_r_i32           0xb8
#define FAIL_IF(expr)       do { if (expr) return compiler->nError; } while (0)

#define LEA_r_m             0x8d
#define IS_HALFWORD(x)      ((x) <= HALFWORD_MAX && (x) >= HALFWORD_MIN)
#define SLJIT_MEM1(r1)      (SLJIT_MEM | (r1))
#define SLJIT_MEM2(r1, r2)  (SLJIT_MEM | (r1) | TO_OFFS_REG(r2))
#define SLJIT_ERR_UNSUPPORTED 4
#define EX86_BIN_INS        0x0010
#define EX86_SHIFT_INS      0x0020
#define EX86_REX            0x0040
#define EX86_NO_REXW        0x0080
#define EX86_BYTE_ARG       0x0100
#define EX86_HALF_ARG       0x0200
#define EX86_PREF_66        0x0400
#define EX86_PREF_F2        0x0800
#define EX86_PREF_F3        0x1000
#define EX86_SSE2_OP1       0x2000
#define EX86_SSE2_OP2       0x4000
#define EX86_SSE2           (EX86_SSE2_OP1 | EX86_SSE2_OP2)
#define GROUP_0F            0x0f
#define MOVSX_r_rm8         0xbe
#define MOVZX_r_rm8         0xb6
#define MOVSX_r_rm16        0xbf
#define MOVZX_r_rm16        0xb7
#define MOVSXD_r_rm         0x63
#define MOV_rm8_i8          0xc6
#define MOV_rm8_r8          0x88
#define SLJIT_SUCCESS       0
typedef int sljit_s32;
#define SLJIT_UNLIKELY(x)   (x)
#define SLJIT_LIKELY(x)     (x)
typedef unsigned char sljit_u8;
typedef signed char sljit_s8;
typedef unsigned long long sljit_uw;
#define GROUP_F7            0xf7
#define GROUP_FF            0xff
#define EMIT_MOV(compiler, dst, dstw, src, srcw) FAIL_IF(sub_00000001412E9730(compiler, dst, dstw, src, srcw))

#define CALL_i32    0xe8
#define CALL_rm        (/* GROUP_FF */ 2 << 3)
#define JMP_i32        0xe9
#define JMP_i8        0xeb
#define JMP_rm        (/* GROUP_FF */ 4 << 3)
#define MOD_REG        0xc0
#define REX_W        0x48
#define SLJIT_FAST_CALL            25
#define SLJIT_JUMP            24

struct Label_1412E82D0
{
    Label_1412E82D0* next;                  // 0x00
    sljit_uw addr;                          // 0x08
    sljit_uw size;                          // 0x10
};

struct Jump_1412E82D0
{
    Jump_1412E82D0* next;                   // 0x00
    sljit_uw addr;                          // 0x08
    sljit_sw flags;                         // 0x10
    union {
        sljit_uw target;
        Label_1412E82D0* label;
    } u;                                    // 0x18
};

__forceinline sljit_u8 call_1412E8220(sljit_s32 a0) { return (sljit_u8)callee_1412E8220::sub_00000001412E8220((int)a0); }

#define get_jump_code call_1412E8220
#define JUMP_LABEL 0x1
#define PATCH_MB   0x4
#define PATCH_MW   0x8
#define PATCH_MD   0x10

static inline sljit_u8* generate_far_jump_code(Jump_1412E82D0* jump, sljit_u8* code_ptr, sljit_s32 type)
{
    if (type < SLJIT_JUMP) {
        /* Invert type. */
        *code_ptr++ = get_jump_code(type ^ 0x1) - 0x10;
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

// 0x00000001412E82D0
sljit_u8* sub_00000001412E82D0(Jump_1412E82D0* jump, sljit_u8* code_ptr, sljit_u8* code, sljit_s32 type)
{
    sljit_s32 short_jump;
    sljit_uw label_addr;

    if (jump->flags & JUMP_LABEL)
        label_addr = (sljit_uw)(code + jump->u.label->size);
    else
        label_addr = jump->u.target;
    short_jump = (sljit_sw)(label_addr - (jump->addr + 2)) >= -128 && (sljit_sw)(label_addr - (jump->addr + 2)) <= 127;

    if ((sljit_sw)(label_addr - (jump->addr + 1)) > HALFWORD_MAX || (sljit_sw)(label_addr - (jump->addr + 1)) < HALFWORD_MIN)
        return generate_far_jump_code(jump, code_ptr, type);

    if (type == SLJIT_JUMP) {
        if (short_jump)
            *code_ptr++ = JMP_i8;
        else
            *code_ptr++ = JMP_i32;
        jump->addr++;
    }
    else if (type >= SLJIT_FAST_CALL) {
        short_jump = 0;
        *code_ptr++ = CALL_i32;
        jump->addr++;
    }
    else if (short_jump) {
        *code_ptr++ = get_jump_code(type) - 0x10;
        jump->addr++;
    }
    else {
        *code_ptr++ = GROUP_0F;
        *code_ptr++ = get_jump_code(type);
        jump->addr += 2;
    }

    if (short_jump) {
        jump->flags |= PATCH_MB;
        code_ptr += sizeof(sljit_s8);
    } else {
        jump->flags |= PATCH_MW;
        code_ptr += sizeof(sljit_s32);
    }

    return code_ptr;
}
