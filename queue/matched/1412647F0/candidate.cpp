// sljit's x86-64 fast_enter (PCRE 8.38 bundle, BSD licence): pops the return address into dst, a register
// (POP r, with REX.B for r8-r15) or memory (POP r/m through the instruction encoder, 0x1412642A0). Every caller passes
// dstw 0, so the build folded that argument away; dst == SLJIT_MEM1(SLJIT_SP) adds the local area offset.

typedef int sljit_si;
typedef long long sljit_sw;
typedef unsigned char sljit_ub;
typedef signed char sljit_sb;

struct Compiler_141263C50
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
    char pad70[0x80 - 0x70];
    int nMode32;                            // 0x80
    int nLocalSize;                         // 0x84
};

struct Pool_1412635A0;
void* sub_00000001412635A0(Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0
sljit_ub* sub_00000001412642A0(Compiler_141263C50* compiler, sljit_si size, sljit_si a, sljit_sw imma, sljit_si b, sljit_sw immb);   // 0x00000001412642A0


#define SLJIT_UNUSED        0
#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_SP            (SLJIT_NUMBER_OF_REGISTERS + 1)
#define TMP_REG2            (SLJIT_NUMBER_OF_REGISTERS + 3)
#define SLJIT_MEM           0x80
#define SLJIT_IMM           0x40
#define REG_MASK            0x3f
#define OFFS_REG(reg)       (((reg) >> 8) & REG_MASK)
#define OFFS_REG_MASK       (REG_MASK << 8)
#define TO_OFFS_REG(reg)    ((reg) << 8)
#define SLJIT_MEM1_SP       (SLJIT_MEM | SLJIT_SP)

 /* sljit's Win64 register maps (sljitNativeX86_64.c / sljitNativeX86_common.c) */
static const sljit_ub reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};
static const sljit_ub reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 2, 3, 4, 5, 5, 6, 7, 7, 6, 3, 4, 0, 1
};

#define REX_B               0x41
#define POP_r               0x58
#define POP_rm              0x8f
#define FAST_IS_REG(reg)    ((reg) <= REG_MASK)
#define INC_SIZE(s)         (*inst++ = (s), compiler->nSize += (s))

// 0x00000001412647F0
sljit_si sub_00000001412647F0(Compiler_141263C50* compiler, sljit_si dst)
{
    sljit_ub* inst;
    sljit_sw dstw = 0;

    if (compiler->nError)
        return compiler->nError;

    if (dst == SLJIT_MEM1_SP)
        dstw += compiler->nLocalSize;

    if (FAST_IS_REG(dst)) {
        if (reg_map[dst] < 8) {
            inst = (sljit_ub*)sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(compiler), 1 + 1);
            if (!inst)
                return compiler->nError;
            INC_SIZE(1);
            *inst++ = POP_r + reg_lmap[dst];
            return 0;
        }

        inst = (sljit_ub*)sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(compiler), 1 + 2);
        if (!inst)
            return compiler->nError;
        INC_SIZE(2);
        *inst++ = REX_B;
        *inst++ = POP_r + reg_lmap[dst];
        return 0;
    }

    /* REX_W is not necessary (src is not immediate). */
    compiler->nMode32 = 1;
    inst = sub_00000001412642A0(compiler, 1, 0, 0, dst, dstw);
    if (!inst)
        return compiler->nError;
    *inst++ = POP_rm;
    return 0;
}
