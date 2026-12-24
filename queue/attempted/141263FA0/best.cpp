// sljit's return-sequence emitter for x86-64 Windows (sljitNativeX86_64.c, BSD licence), as PCRE's JIT uses it (op, src and
// srcw folded away by the callers): restores xmm6 when float registers were used, frees the local area, pops the
// scratch and saved registers the prologue pushed, and ends with ret. The last ensure_buf is inlined.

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

struct Pool_1412635A0;

struct Compiler_141263FA0
{
    sljit_s32 nError;                       // 0x00
    char pad04[0x40 - 0x04];
    Block_1412635A0* pBuf;                  // 0x40
    char pad48[0x50 - 0x48];
    sljit_s32 nScratches;                   // 0x50
    sljit_s32 nSaveds;                      // 0x54
    sljit_s32 nFscratches;                  // 0x58
    sljit_s32 nFsaveds;                     // 0x5c
    sljit_s32 nLocalSize;                   // 0x60
    char pad64[0x68 - 0x64];
    sljit_uw nSize;                         // 0x68
};

void* sub_00000001412635A0(Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0
void sub_00000001414F7728();   // 0x00000001414F7728

#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_NUMBER_OF_SAVED_REGISTERS 8
#define SLJIT_S0 (SLJIT_NUMBER_OF_REGISTERS)
#define SLJIT_FIRST_SAVED_REG (SLJIT_S0 + 1 - SLJIT_NUMBER_OF_SAVED_REGISTERS)

static const sljit_u8 reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};
static const sljit_u8 reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 2, 3, 4, 5, 5, 6, 7, 7, 6, 3, 4, 0, 1
};

#define REX_W 0x48
#define REX_B 0x41
#define GROUP_0F 0x0f
#define GROUP_BINARY_81 0x81
#define GROUP_BINARY_83 0x83
#define MOD_REG 0xc0
#define ADD (0 << 3)
#define POP_r 0x58
#define RET_near 0xc3
#define SLJIT_ERR_ALLOC_FAILED 2
#define SLJIT_SUCCESS 0

#define FAIL_IF(expr) do { if (expr) return compiler->nError; } while (0)
#define INC_SIZE(s) (*inst++ = (s), compiler->nSize += (s))
#define POP_REG(r) (*inst++ = (POP_r + (r)))
#define RET() (*inst++ = (RET_near))

static inline void* ensure_buf(Compiler_141263FA0* compiler, sljit_uw size)
{
    return sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(compiler), size);
}

static inline void sljit_unaligned_store_s32(void* addr, sljit_s32 value)
{
    *(sljit_s32*)addr = value;
}

static inline void* ensure_buf_inline(Compiler_141263FA0* compiler, sljit_uw size)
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

// 0x0000000141263FA0
sljit_s32 sub_0000000141263FA0(Compiler_141263FA0* compiler)
{
    sljit_s32 i, tmp, size;
    sljit_u8* inst;

    if (compiler->nError)
        return compiler->nError;

    if (compiler->nFscratches >= 6 || compiler->nFsaveds >= 1)
    {
        inst = (sljit_u8*)ensure_buf(compiler, 1 + 5);
        FAIL_IF(!inst);
        INC_SIZE(5);
        *inst++ = GROUP_0F;
        sljit_unaligned_store_s32(inst, 0x20247428);
    }

    if (compiler->nLocalSize > 0)
    {
        if (compiler->nLocalSize <= 127)
        {
            inst = (sljit_u8*)ensure_buf(compiler, 1 + 4);
            FAIL_IF(!inst);
            INC_SIZE(4);
            *inst++ = REX_W;
            *inst++ = GROUP_BINARY_83;
            *inst++ = MOD_REG | ADD | 4;
            *inst = compiler->nLocalSize;
        }
        else
        {
            inst = (sljit_u8*)ensure_buf(compiler, 1 + 7);
            FAIL_IF(!inst);
            INC_SIZE(7);
            *inst++ = REX_W;
            *inst++ = GROUP_BINARY_81;
            *inst++ = MOD_REG | ADD | 4;
            sljit_unaligned_store_s32(inst, compiler->nLocalSize);
        }
    }

    tmp = compiler->nScratches;
    for (i = SLJIT_FIRST_SAVED_REG; i <= tmp; i++)
    {
        size = reg_map[i] >= 8 ? 2 : 1;
        inst = (sljit_u8*)ensure_buf(compiler, 1 + size);
        FAIL_IF(!inst);
        INC_SIZE(size);
        if (reg_map[i] >= 8)
            *inst++ = REX_B;
        POP_REG(reg_lmap[i]);
    }

    tmp = compiler->nSaveds < SLJIT_NUMBER_OF_SAVED_REGISTERS ? (SLJIT_S0 + 1 - compiler->nSaveds) : SLJIT_FIRST_SAVED_REG;
    for (i = tmp; i <= SLJIT_S0; i++)
    {
        size = reg_map[i] >= 8 ? 2 : 1;
        inst = (sljit_u8*)ensure_buf(compiler, 1 + size);
        FAIL_IF(!inst);
        INC_SIZE(size);
        if (reg_map[i] >= 8)
            *inst++ = REX_B;
        POP_REG(reg_lmap[i]);
    }

    inst = (sljit_u8*)ensure_buf_inline(compiler, 1 + 1);
    FAIL_IF(!inst);
    INC_SIZE(1);
    RET();
    return SLJIT_SUCCESS;
}
