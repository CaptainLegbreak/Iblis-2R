#include <intrin.h>
// sljit's sljit emit_cmov for x86-64 (sljitNativeX86_common.c 8.4x, BSD licence): emits a cmovcc into dst_reg,
// falling back to the generic jump-and-move form when the CPU has no cmov.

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
};

struct Pool_1412635A0;
void* sub_00000001412635A0(Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0
int sub_0000000141263C50(Compiler_141263C50* pCompiler, int nReg, long long nImm);   // 0x0000000141263C50
int sub_0000000141264210(Compiler_141263C50* pCompiler, unsigned char nRex, unsigned char nOpcode, long long nImm);   // 0x0000000141264210
sljit_ub* sub_00000001412642A0(Compiler_141263C50* compiler, sljit_si size, sljit_si a, sljit_sw imma, sljit_si b, sljit_sw immb);   // 0x00000001412642A0
sljit_si sub_0000000141264C50(Compiler_141263C50* compiler, sljit_si dst, sljit_sw dstw, sljit_si src, sljit_sw srcw);   // 0x0000000141264C50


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

#define SLJIT_I32_OP        0x100

static __forceinline sljit_si emit_mov(Compiler_141263C50* compiler,
    sljit_si dst, sljit_sw dstw,
    sljit_si src, sljit_sw srcw)
{
    sljit_ub* inst;

    if (FAST_IS_REG(src)) {
        inst = sub_00000001412642A0(compiler, 1, src, 0, dst, dstw);
        FAIL_IF(!inst);
        *inst = MOV_rm_r;
        return 0;
    }
    if (src & SLJIT_IMM) {
        if (FAST_IS_REG(dst)) {
            if (!compiler->nMode32) {
                if (NOT_HALFWORD(srcw))
                    return sub_0000000141263C50(compiler, dst, srcw);
            }
            else
                return sub_0000000141264210(compiler, (reg_map[dst] >= 8) ? REX_B : 0, MOV_r_i32 + reg_lmap[dst], srcw);
        }
        if (!compiler->nMode32 && NOT_HALFWORD(srcw)) {
            FAIL_IF(sub_0000000141263C50(compiler, TMP_REG1, srcw));
            inst = sub_00000001412642A0(compiler, 1, TMP_REG1, 0, dst, dstw);
            FAIL_IF(!inst);
            *inst = MOV_rm_r;
            return 0;
        }
        inst = sub_00000001412642A0(compiler, 1, SLJIT_IMM, srcw, dst, dstw);
        FAIL_IF(!inst);
        *inst = MOV_rm_i32;
        return 0;
    }
    if (FAST_IS_REG(dst)) {
        inst = sub_00000001412642A0(compiler, 1, dst, 0, src, srcw);
        FAIL_IF(!inst);
        *inst = MOV_r_rm;
        return 0;
    }

    /* Memory to memory move. Requires two instruction. */
    inst = sub_00000001412642A0(compiler, 1, TMP_REG1, 0, src, srcw);
    FAIL_IF(!inst);
    *inst = MOV_r_rm;
    inst = sub_00000001412642A0(compiler, 1, TMP_REG1, 0, dst, dstw);
    FAIL_IF(!inst);
    *inst = MOV_rm_r;
    return 0;
}

extern int g_0000000141C353E8;   // 0x0000000141C353E8
unsigned char sub_0000000141263740(int nFormat);   // 0x0000000141263740
sljit_s32 sub_00000001412636A0(Compiler_141263C50* compiler, sljit_s32 type, sljit_s32 dst_reg, sljit_s32 src, sljit_sw srcw);   // 0x00000001412636A0

#define cpu_has_cmov g_0000000141C353E8

static __forceinline void get_cpu_features(void)
{
    int CPUInfo[4];
    __cpuid(CPUInfo, 1);
    cpu_has_cmov = (((unsigned int)CPUInfo[3]) >> 15) & 0x1;
}

static __forceinline sljit_s32 has_cmov(void)
{
    if (cpu_has_cmov == -1)
        get_cpu_features();
    return cpu_has_cmov;
}

// 0x0000000141267DB0
sljit_s32 sub_0000000141267DB0(Compiler_141263C50* compiler, sljit_s32 type,
    sljit_s32 dst_reg,
    sljit_s32 src, sljit_sw srcw)
{
    sljit_u8* inst;

    if (compiler->nError)
        return compiler->nError;

    // Every caller passes a register or a zero immediate here, so the build drops srcw.
    srcw = 0;

    if (!has_cmov())
        return sub_00000001412636A0(compiler, type, dst_reg, src, srcw);

    compiler->nMode32 = dst_reg & SLJIT_I32_OP;
    dst_reg &= ~SLJIT_I32_OP;

    if (SLJIT_UNLIKELY(src & SLJIT_IMM)) {
        EMIT_MOV(compiler, TMP_REG1, 0, SLJIT_IMM, srcw);
        src = TMP_REG1;
        srcw = 0;
    }

    inst = sub_00000001412642A0(compiler, 2, dst_reg, 0, src, srcw);
    FAIL_IF(!inst);
    *inst++ = GROUP_0F;
    *inst = sub_0000000141263740(type & 0xff) - 0x40;
    return SLJIT_SUCCESS;
}
