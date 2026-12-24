// sljit's prologue emitter for x86-64 Windows (sljitNativeX86_64.c, BSD licence, the 8.3x/8.4x form with locals_offset),
// as PCRE's JIT calls it: one argument, 5 scratch and 5 saved registers, no float registers (all folded by LTCG; only
// local_size is still read). Pushes the saved registers, moves the argument into S0, and reserves the frame, calling
// sljit_grow_stack (0x141263BF0) through an indirect call when the frame is over 1 KB. The argument move, the
// grow-stack instruction and the call setup (the ijump step) are inlined.

typedef unsigned char sljit_u8;
typedef int sljit_s32;
typedef long long sljit_sw;
typedef unsigned long long sljit_uw;

struct Block_1412635A0
{
    Block_1412635A0* pNext;                 // 0x00
    unsigned long long nUsed;               // 0x08
    unsigned char aData[0xFF0];             // 0x10
};

struct Jump_141263CD0
{
    Jump_141263CD0* next;                   // 0x00
    sljit_uw addr;                          // 0x08
    sljit_sw flags;                         // 0x10
    sljit_uw target;                        // 0x18
};

struct Compiler_141263CD0
{
    sljit_s32 nError;                       // 0x00
    sljit_s32 nOptions;                     // 0x04
    char pad08[0x10 - 0x08];
    Jump_141263CD0* jumps;                  // 0x10
    char pad18[0x28 - 0x18];
    Jump_141263CD0* last_jump;              // 0x28
    char pad30[0x40 - 0x30];
    Block_1412635A0* pBuf;                  // 0x40
    char pad48[0x50 - 0x48];
    sljit_s32 nScratches;                   // 0x50
    sljit_s32 nSaveds;                      // 0x54
    sljit_s32 nFscratches;                  // 0x58
    sljit_s32 nFsaveds;                     // 0x5c
    sljit_s32 nLocalSize;                   // 0x60
    char pad64[0x68 - 0x64];
    sljit_uw nSize;                         // 0x68
    char pad70[0x84 - 0x70];
    sljit_s32 nLocalsOffset;                // 0x84
};

struct Pool_1412635A0;
struct Pool_141263620;
struct Compiler_141263C50;

void* sub_00000001412635A0(Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0
void* sub_0000000141263620(Pool_141263620* pPool, unsigned long long nSize);   // 0x0000000141263620
int sub_0000000141264760(Compiler_141263C50* pCompiler, int nOp);   // 0x0000000141264760
void sub_0000000141263BF0(unsigned __int64 nSize);   // 0x0000000141263BF0
void sub_00000001414F7728();   // 0x00000001414F7728

#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_NUMBER_OF_SCRATCH_REGISTERS 5
#define SLJIT_NUMBER_OF_SAVED_REGISTERS 8
#define SLJIT_S0 (SLJIT_NUMBER_OF_REGISTERS)
#define SLJIT_FIRST_SAVED_REG (SLJIT_S0 + 1 - SLJIT_NUMBER_OF_SAVED_REGISTERS)
#define SLJIT_R0 1
#define SLJIT_IMM 0x40
#define SLJIT_CALL1 0x1b
#define JUMP_ADDR 0x2
#define SLJIT_LOCALS_OFFSET (compiler->nLocalsOffset)

#define GET_SAVED_REGISTERS_SIZE(scratches, saveds, extra) \
    (((scratches < SLJIT_NUMBER_OF_SCRATCH_REGISTERS ? 0 : (scratches - SLJIT_NUMBER_OF_SCRATCH_REGISTERS)) + \
        (saveds < SLJIT_NUMBER_OF_SAVED_REGISTERS ? saveds : SLJIT_NUMBER_OF_SAVED_REGISTERS) + \
        extra) * (sljit_s32)sizeof(sljit_uw))

static const sljit_u8 reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};
static const sljit_u8 reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 2, 3, 4, 5, 5, 6, 7, 7, 6, 3, 4, 0, 1
};

#define REX_W 0x48
#define REX_B 0x41
#define MOV_r_rm 0x8b
#define MOV_rm_i32 0xc7
#define GROUP_BINARY_81 0x81
#define GROUP_BINARY_83 0x83
#define MOD_REG 0xc0
#define SUB (5 << 3)
#define PUSH_r 0x50
#define SLJIT_ERR_ALLOC_FAILED 2
#define SLJIT_SUCCESS 0

#define FAIL_IF(expr) do { if (expr) return compiler->nError; } while (0)
#define FAIL_IF_NULL(ptr) do { if (!(ptr)) { compiler->nError = SLJIT_ERR_ALLOC_FAILED; return SLJIT_ERR_ALLOC_FAILED; } } while (0)
#define INC_SIZE(s) (*inst++ = (s), compiler->nSize += (s))
#define PUSH_REG(r) (*inst++ = (PUSH_r + (r)))

static inline void* ensure_buf(Compiler_141263CD0* compiler, sljit_uw size)
{
    return sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(compiler), size);
}

static __forceinline void* ensure_buf_inline(Compiler_141263CD0* compiler, sljit_uw size)
{
    Block_1412635A0* new_frag;
    if (compiler->pBuf->nUsed + size <= sizeof(compiler->pBuf->aData))
    {
        sljit_u8* ret = compiler->pBuf->aData + compiler->pBuf->nUsed;
        compiler->pBuf->nUsed += size;
        return ret;
    }
    new_frag = (Block_1412635A0*)reinterpret_cast<void* (*)(unsigned long long)>(sub_00000001414F7728)(sizeof(Block_1412635A0));
    if (!new_frag)
    {
        compiler->nError = SLJIT_ERR_ALLOC_FAILED;
        return nullptr;
    }
    new_frag->pNext = compiler->pBuf;
    compiler->pBuf = new_frag;
    new_frag->nUsed = size;
    return new_frag->aData;
}

static __forceinline void set_jump(Jump_141263CD0* jump, Compiler_141263CD0* compiler, sljit_s32 flags)
{
    jump->next = nullptr;
    jump->flags = flags;
    if (compiler->last_jump)
        compiler->last_jump->next = jump;
    else
        compiler->jumps = jump;
    compiler->last_jump = jump;
}

static __forceinline sljit_s32 sljit_ijump_imm(Compiler_141263CD0* compiler, sljit_s32 type, sljit_sw srcw)
{
    sljit_u8* inst;
    Jump_141263CD0* jump;

    if (compiler->nError)
        return compiler->nError;

    if (type >= SLJIT_CALL1)
        FAIL_IF(sub_0000000141264760(reinterpret_cast<Compiler_141263C50*>(compiler), type));

    jump = (Jump_141263CD0*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(compiler), sizeof(Jump_141263CD0));
    FAIL_IF_NULL(jump);
    set_jump(jump, compiler, JUMP_ADDR);
    jump->target = srcw;

    compiler->nSize += 10 + 3;
    inst = (sljit_u8*)ensure_buf(compiler, 2);
    FAIL_IF_NULL(inst);

    *inst++ = 0;
    *inst++ = type + 2;
    return SLJIT_SUCCESS;
}

// 0x0000000141263CD0
sljit_s32 sub_0000000141263CD0(Compiler_141263CD0* compiler,
    sljit_s32 options, sljit_s32 args, sljit_s32 scratches, sljit_s32 saveds,
    sljit_s32 fscratches, sljit_s32 fsaveds, sljit_s32 local_size)
{
    sljit_s32 i, tmp, size, saved_register_size;
    sljit_u8* inst;

    if (compiler->nError)
        return compiler->nError;

    compiler->nOptions = 0;
    compiler->nScratches = 5;
    compiler->nSaveds = 5;
    compiler->nFscratches = 0;
    compiler->nFsaveds = 0;

    compiler->nLocalsOffset = ((5 > 2) ? 4 : 2) * sizeof(sljit_sw);

    saved_register_size = GET_SAVED_REGISTERS_SIZE(5, 5, 1);

    tmp = 5 < SLJIT_NUMBER_OF_SAVED_REGISTERS ? (SLJIT_S0 + 1 - 5) : SLJIT_FIRST_SAVED_REG;
    for (i = SLJIT_S0; i >= tmp; i--)
    {
        size = reg_map[i] >= 8 ? 2 : 1;
        inst = (sljit_u8*)ensure_buf(compiler, 1 + size);
        FAIL_IF(!inst);
        INC_SIZE(size);
        if (reg_map[i] >= 8)
            *inst++ = REX_B;
        PUSH_REG(reg_lmap[i]);
    }

    size = 1 * 3;
    inst = (sljit_u8*)ensure_buf_inline(compiler, 1 + size);
    FAIL_IF(!inst);
    INC_SIZE(size);
    *inst++ = REX_W;
    *inst++ = MOV_r_rm;
    *inst++ = MOD_REG | (reg_map[SLJIT_S0] << 3) | 0x1;

    local_size = ((local_size + SLJIT_LOCALS_OFFSET + saved_register_size + 15) & ~15) - saved_register_size;
    compiler->nLocalSize = local_size;

    if (local_size > 1024)
    {
        inst = (sljit_u8*)ensure_buf_inline(compiler, 1 + 4 + (3 + sizeof(sljit_s32)));
        FAIL_IF(!inst);
        INC_SIZE(4 + (3 + sizeof(sljit_s32)));
        *inst++ = REX_W;
        *inst++ = GROUP_BINARY_83;
        *inst++ = MOD_REG | SUB | 4;
        if (saved_register_size & 0x8)
        {
            *inst++ = 5 * sizeof(sljit_sw);
            local_size -= 5 * sizeof(sljit_sw);
        }
        else
        {
            *inst++ = 4 * sizeof(sljit_sw);
            local_size -= 4 * sizeof(sljit_sw);
        }
        *inst++ = REX_W;
        *inst++ = MOV_rm_i32;
        *inst++ = MOD_REG | reg_lmap[SLJIT_R0];
        *(sljit_s32*)inst = local_size;
        FAIL_IF(sljit_ijump_imm(compiler, SLJIT_CALL1, (sljit_sw)&sub_0000000141263BF0));
    }

    if (local_size > 0)
    {
        if (local_size <= 127)
        {
            inst = (sljit_u8*)ensure_buf(compiler, 1 + 4);
            FAIL_IF(!inst);
            INC_SIZE(4);
            *inst++ = REX_W;
            *inst++ = GROUP_BINARY_83;
            *inst++ = MOD_REG | SUB | 4;
            *inst++ = local_size;
        }
        else
        {
            inst = (sljit_u8*)ensure_buf(compiler, 1 + 7);
            FAIL_IF(!inst);
            INC_SIZE(7);
            *inst++ = REX_W;
            *inst++ = GROUP_BINARY_81;
            *inst++ = MOD_REG | SUB | 4;
            *(sljit_s32*)inst = local_size;
            inst += sizeof(sljit_s32);
        }
    }

    return SLJIT_SUCCESS;
}
