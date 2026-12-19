// sljit's emit_shift for x86-64 (sljitNativeX86_common.c 8.4x, BSD licence): emits shl/shr/sar of src1 by src2 into dst; a
// variable count has to sit in ecx, so it saves and restores the register that SLJIT_PREF_SHIFT_REG (R2) maps to around the shift.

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
#define EMIT_MOV(compiler, dst, dstw, src, srcw) FAIL_IF(sub_00000001412E9730(compiler, dst, dstw, src, srcw))

static inline sljit_si emit_mov(Compiler_1412E8730* compiler,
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


#define ADDRESSING_DEPENDS_ON(exp, reg) \
    (((exp) & SLJIT_MEM) && (((exp) & REG_MASK) == reg || OFFS_REG(exp) == reg))
#define SLOW_IS_REG(reg)    ((reg) > 0 && (reg) <= REG_MASK)

#define SLJIT_PREF_SHIFT_REG 3
// 0x00000001412EB9A0
sljit_s32 sub_00000001412EB9A0(Compiler_1412E8730* compiler,
    sljit_u8 mode,
    sljit_s32 dst, sljit_sw dstw,
    sljit_s32 src1, sljit_sw src1w,
    sljit_s32 src2, sljit_sw src2w)
{
    sljit_u8* inst;

    if ((src2 & SLJIT_IMM) || (src2 == SLJIT_PREF_SHIFT_REG)) {
        if (dst == src1 && dstw == src1w) {
            inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, src2, src2w, dst, dstw);
            FAIL_IF(!inst);
            *inst |= mode;
            return SLJIT_SUCCESS;
        }
        if (dst == SLJIT_UNUSED) {
            EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
            inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, src2, src2w, TMP_REG1, 0);
            FAIL_IF(!inst);
            *inst |= mode;
            return SLJIT_SUCCESS;
        }
        if (dst == SLJIT_PREF_SHIFT_REG && src2 == SLJIT_PREF_SHIFT_REG) {
            EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
            inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, SLJIT_PREF_SHIFT_REG, 0, TMP_REG1, 0);
            FAIL_IF(!inst);
            *inst |= mode;
            EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, TMP_REG1, 0);
            return SLJIT_SUCCESS;
        }
        if (FAST_IS_REG(dst)) {
            EMIT_MOV(compiler, dst, 0, src1, src1w);
            inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, src2, src2w, dst, 0);
            FAIL_IF(!inst);
            *inst |= mode;
            return SLJIT_SUCCESS;
        }

        EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
        inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, src2, src2w, TMP_REG1, 0);
        FAIL_IF(!inst);
        *inst |= mode;
        FAIL_IF(emit_mov(compiler, dst, dstw, TMP_REG1, 0));
        return SLJIT_SUCCESS;
    }

    if (dst == SLJIT_PREF_SHIFT_REG) {
        EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
        EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, src2, src2w);
        inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, SLJIT_PREF_SHIFT_REG, 0, TMP_REG1, 0);
        FAIL_IF(!inst);
        *inst |= mode;
        EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, TMP_REG1, 0);
    }
    else if (FAST_IS_REG(dst) && dst != src2 && !ADDRESSING_DEPENDS_ON(src2, dst)) {
        if (src1 != dst)
            EMIT_MOV(compiler, dst, 0, src1, src1w);
        EMIT_MOV(compiler, TMP_REG1, 0, SLJIT_PREF_SHIFT_REG, 0);
        EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, src2, src2w);
        inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, SLJIT_PREF_SHIFT_REG, 0, dst, 0);
        FAIL_IF(!inst);
        *inst |= mode;
        EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, TMP_REG1, 0);
    }
    else {
        /* This case is complex since ecx itself may be used for
           addressing, and this case must be supported as well. */
        EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
        EMIT_MOV(compiler, TMP_REG2, 0, SLJIT_PREF_SHIFT_REG, 0);
        EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, src2, src2w);
        inst = sub_00000001412E8D80(compiler, 1 | EX86_SHIFT_INS, SLJIT_PREF_SHIFT_REG, 0, TMP_REG1, 0);
        FAIL_IF(!inst);
        *inst |= mode;
        EMIT_MOV(compiler, SLJIT_PREF_SHIFT_REG, 0, TMP_REG2, 0);
        EMIT_MOV(compiler, dst, dstw, TMP_REG1, 0);
    }

    return SLJIT_SUCCESS;
}

