#include <intrin.h>
// sljit's emit_clz for x86-64 (sljitNativeX86_common.c, BSD licence): counts leading zeros with bsr, using cmov
// (or the generic jump-and-move form) to give the full width for a zero input.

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
sljit_si sub_00000001412E9730(Compiler_1412E8730* compiler, sljit_si dst, sljit_sw dstw, sljit_si src, sljit_sw srcw);   // 0x00000001412E9730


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
#define EMIT_MOV(compiler, dst, dstw, src, srcw) FAIL_IF(emit_mov(compiler, dst, dstw, src, srcw))

static __forceinline sljit_si emit_mov(Compiler_1412E8730* compiler,
    sljit_si dst, sljit_sw dstw,
    sljit_si src, sljit_sw srcw)
{
    sljit_ub* inst;

    if (FAST_IS_REG(src)) {
        inst = sub_00000001412E8D80(compiler, 1, src, 0, dst, dstw);
        FAIL_IF(!inst);
        *inst = MOV_rm_r;
        return 0;
    }
    if (src & SLJIT_IMM) {
        if (FAST_IS_REG(dst)) {
            if (!compiler->nMode32) {
                if (NOT_HALFWORD(srcw))
                    return sub_00000001412E8730(compiler, dst, srcw);
            }
            else
                return sub_00000001412E8CF0(compiler, (reg_map[dst] >= 8) ? REX_B : 0, MOV_r_i32 + reg_lmap[dst], srcw);
        }
        if (!compiler->nMode32 && NOT_HALFWORD(srcw)) {
            FAIL_IF(sub_00000001412E8730(compiler, TMP_REG1, srcw));
            inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, dst, dstw);
            FAIL_IF(!inst);
            *inst = MOV_rm_r;
            return 0;
        }
        inst = sub_00000001412E8D80(compiler, 1, SLJIT_IMM, srcw, dst, dstw);
        FAIL_IF(!inst);
        *inst = MOV_rm_i32;
        return 0;
    }
    if (FAST_IS_REG(dst)) {
        inst = sub_00000001412E8D80(compiler, 1, dst, 0, src, srcw);
        FAIL_IF(!inst);
        *inst = MOV_r_rm;
        return 0;
    }

    /* Memory to memory move. Requires two instruction. */
    inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, src, srcw);
    FAIL_IF(!inst);
    *inst = MOV_r_rm;
    inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, dst, dstw);
    FAIL_IF(!inst);
    *inst = MOV_rm_r;
    return 0;
}

extern int g_0000000141D24608;   // 0x0000000141D24608
sljit_s32 sub_00000001412E8180(Compiler_1412E8730* compiler, sljit_s32 type, sljit_s32 dst_reg, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E8180

#define cpu_has_cmov g_0000000141D24608
#ifndef BSR_r_rm
#define BSR_r_rm (/* GROUP_0F */ 0xbd)
#endif
#ifndef CMOVE_r_rm
#define CMOVE_r_rm (/* GROUP_0F */ 0x44)
#endif
#ifndef XOR
#define XOR (/* BINARY */ 6 << 3)
#endif
#ifndef GROUP_0F
#define GROUP_0F 0x0f
#endif
#ifndef SLJIT_I32_OP
#define SLJIT_I32_OP 0x100
#endif
#ifndef SLJIT_EQUAL
#define SLJIT_EQUAL 0
#endif

static __forceinline void get_cpu_features(void)
{
    int CPUInfo[4];
    __cpuid(CPUInfo, 1);
    cpu_has_cmov = (((unsigned int)CPUInfo[3]) >> 15) & 0x1;
}

// 0x00000001412E9CC0
sljit_s32 sub_00000001412E9CC0(Compiler_1412E8730* compiler, unsigned int op_flags,
    sljit_s32 dst, sljit_sw dstw,
    sljit_s32 src, sljit_sw srcw)
{
    sljit_u8* inst;
    sljit_s32 dst_r;

    if (SLJIT_UNLIKELY(src & SLJIT_IMM)) {
        EMIT_MOV(compiler, TMP_REG1, 0, SLJIT_IMM, srcw);
        src = TMP_REG1;
        srcw = 0;
    }

    if (cpu_has_cmov == -1)
        get_cpu_features();

    dst_r = FAST_IS_REG(dst) ? dst : TMP_REG1;

    inst = sub_00000001412E8D80(compiler, 2, dst_r, 0, src, srcw);
    FAIL_IF(!inst);
    *inst++ = GROUP_0F;
    *inst = BSR_r_rm;


    if (cpu_has_cmov) {
        EMIT_MOV(compiler, TMP_REG2, 0, SLJIT_IMM, !(op_flags & SLJIT_I32_OP) ? (64 + 63) : (32 + 31));

        inst = sub_00000001412E8D80(compiler, 2, dst_r, 0, TMP_REG2, 0);
        FAIL_IF(!inst);
        *inst++ = GROUP_0F;
        *inst = CMOVE_r_rm;
    }
    else
        FAIL_IF(sub_00000001412E8180(compiler, SLJIT_EQUAL, dst_r, SLJIT_IMM, !(op_flags & SLJIT_I32_OP) ? (64 + 63) : (32 + 31)));

    inst = sub_00000001412E8D80(compiler, 1 | EX86_BIN_INS, SLJIT_IMM, !(op_flags & SLJIT_I32_OP) ? 63 : 31, dst_r, 0);

    FAIL_IF(!inst);
    *(inst + 1) |= XOR;

    if (dst & SLJIT_MEM)
        EMIT_MOV(compiler, dst, dstw, TMP_REG1, 0);
    return SLJIT_SUCCESS;
}

