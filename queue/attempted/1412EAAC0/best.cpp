// sljit's emit_cum_binary for x86-64 (sljitNativeX86_common.c 8.3x, BSD licence): emits a commutative two-operand ALU
// op (add, adc, and, or, xor) for dst = src1 op src2, picking the short EAX-immediate, the 81/83 immediate or the r/m forms
// and going through TMP_REG1 when neither source is the destination.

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

#define BINARY_EAX_IMM(op_eax_imm, immw) \
    FAIL_IF(sub_00000001412E8CF0(compiler, (!compiler->nMode32) ? REX_W : 0, (op_eax_imm), immw))
#define BINARY_IMM(op_imm, op_mr, immw, arg, argw) \
    if (IS_HALFWORD(immw) || compiler->nMode32) { \
        inst = sub_00000001412E8D80(compiler, 1 | EX86_BIN_INS, SLJIT_IMM, immw, arg, argw); \
        FAIL_IF(!inst); \
        *(inst + 1) |= (op_imm); \
    } \
    else { \
        FAIL_IF(sub_00000001412E8730(compiler, (arg == TMP_REG1) ? TMP_REG2 : TMP_REG1, immw)); \
        inst = sub_00000001412E8D80(compiler, 1, (arg == TMP_REG1) ? TMP_REG2 : TMP_REG1, 0, arg, argw); \
        FAIL_IF(!inst); \
        *inst = (op_mr); \
    }
#define REX_W        0x48
#define SLJIT_R0    1

// 0x00000001412EAAC0
sljit_si sub_00000001412EAAC0(Compiler_1412E8730* compiler,
    sljit_ub op_rm, sljit_ub op_mr, sljit_ub op_imm, sljit_ub op_eax_imm,
    sljit_si dst, sljit_sw dstw,
    sljit_si src1, sljit_sw src1w,
    sljit_si src2, sljit_sw src2w)
{
    sljit_ub* inst;

    if (dst == SLJIT_UNUSED) {
        EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
        if (src2 & SLJIT_IMM) {
            BINARY_IMM(op_imm, op_mr, src2w, TMP_REG1, 0);
        }
        else {
            inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, src2, src2w);
            FAIL_IF(!inst);
            *inst = op_rm;
        }
        return SLJIT_SUCCESS;
    }

    if (dst == src1 && dstw == src1w) {
        if (src2 & SLJIT_IMM) {
            if ((dst == SLJIT_R0) && (src2w > 127 || src2w < -128) && (compiler->nMode32 || IS_HALFWORD(src2w))) {
                BINARY_EAX_IMM(op_eax_imm, src2w);
            }
            else {
                BINARY_IMM(op_imm, op_mr, src2w, dst, dstw);
            }
        }
        else if (FAST_IS_REG(dst)) {
            inst = sub_00000001412E8D80(compiler, 1, dst, dstw, src2, src2w);
            FAIL_IF(!inst);
            *inst = op_rm;
        }
        else if (FAST_IS_REG(src2)) {
            /* Special exception for the op_flags step. */
            inst = sub_00000001412E8D80(compiler, 1, src2, src2w, dst, dstw);
            FAIL_IF(!inst);
            *inst = op_mr;
        }
        else {
            EMIT_MOV(compiler, TMP_REG1, 0, src2, src2w);
            inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, dst, dstw);
            FAIL_IF(!inst);
            *inst = op_mr;
        }
        return SLJIT_SUCCESS;
    }

    /* Only for cumulative operations. */
    if (dst == src2 && dstw == src2w) {
        if (src1 & SLJIT_IMM) {
            if ((dst == SLJIT_R0) && (src1w > 127 || src1w < -128) && (compiler->nMode32 || IS_HALFWORD(src1w))) {
                BINARY_EAX_IMM(op_eax_imm, src1w);
            }
            else {
                BINARY_IMM(op_imm, op_mr, src1w, dst, dstw);
            }
        }
        else if (FAST_IS_REG(dst)) {
            inst = sub_00000001412E8D80(compiler, 1, dst, dstw, src1, src1w);
            FAIL_IF(!inst);
            *inst = op_rm;
        }
        else if (FAST_IS_REG(src1)) {
            inst = sub_00000001412E8D80(compiler, 1, src1, src1w, dst, dstw);
            FAIL_IF(!inst);
            *inst = op_mr;
        }
        else {
            EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
            inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, dst, dstw);
            FAIL_IF(!inst);
            *inst = op_mr;
        }
        return SLJIT_SUCCESS;
    }

    /* General version. */
    if (FAST_IS_REG(dst)) {
        EMIT_MOV(compiler, dst, 0, src1, src1w);
        if (src2 & SLJIT_IMM) {
            BINARY_IMM(op_imm, op_mr, src2w, dst, 0);
        }
        else {
            inst = sub_00000001412E8D80(compiler, 1, dst, 0, src2, src2w);
            FAIL_IF(!inst);
            *inst = op_rm;
        }
    }
    else {
        /* This version requires less memory writing. */
        EMIT_MOV(compiler, TMP_REG1, 0, src1, src1w);
        if (src2 & SLJIT_IMM) {
            BINARY_IMM(op_imm, op_mr, src2w, TMP_REG1, 0);
        }
        else {
            inst = sub_00000001412E8D80(compiler, 1, TMP_REG1, 0, src2, src2w);
            FAIL_IF(!inst);
            *inst = op_rm;
        }
        EMIT_MOV(compiler, dst, dstw, TMP_REG1, 0);
    }

    return SLJIT_SUCCESS;
}

