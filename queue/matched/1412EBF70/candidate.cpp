// sljit's sljit emit_op2 for x86-64 (sljitNativeX86_common.c 8.4x, BSD licence): emits a two-operand
// integer op; the immediate subtract tries an inlined lea first, the add calls the lea helper.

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
    int nLocalsOffset;                      // 0x84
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

#define ADC        (/* BINARY */ 2 << 3)
#define ADD        (/* BINARY */ 0 << 3)
#define ADJUST_LOCAL_OFFSET(p, i) \
    if ((p) == (SLJIT_MEM1(SLJIT_SP))) \
        (i) += SLJIT_LOCALS_OFFSET;
#define AND        (/* BINARY */ 4 << 3)
#define GET_OPCODE(op) \
    ((op) & ~(SLJIT_I32_OP | SLJIT_SET_Z | VARIABLE_FLAG_MASK))
#define HAS_FLAGS(op) \
    ((op) & (SLJIT_SET_Z | VARIABLE_FLAG_MASK))
#define OR        (/* BINARY */ 1 << 3)
#define SAR        (/* SHIFT */ 7 << 3)
#define SBB        (/* BINARY */ 3 << 3)
#define SHL        (/* SHIFT */ 4 << 3)
#define SHR        (/* SHIFT */ 5 << 3)
#define SLJIT_ADD            (SLJIT_OP2_BASE + 0)
#define SLJIT_ADDC            (SLJIT_OP2_BASE + 1)
#define SLJIT_AND            (SLJIT_OP2_BASE + 5)
#define SLJIT_ASHR            (SLJIT_OP2_BASE + 10)
#define SLJIT_I32_OP        0x100
#define SLJIT_LOCALS_OFFSET (compiler->nLocalsOffset)
#define SLJIT_LSHR            (SLJIT_OP2_BASE + 9)
#define SLJIT_MUL            (SLJIT_OP2_BASE + 4)
#define SLJIT_OP2_BASE            96
#define SLJIT_OR            (SLJIT_OP2_BASE + 6)
#define SLJIT_SET_Z            0x0200
#define SLJIT_SHL            (SLJIT_OP2_BASE + 8)
#define SLJIT_SUB            (SLJIT_OP2_BASE + 2)
#define SLJIT_SUBC            (SLJIT_OP2_BASE + 3)
#define SLJIT_XOR            (SLJIT_OP2_BASE + 7)
#define SUB        (/* BINARY */ 5 << 3)
#define VARIABLE_FLAG_MASK (0x3f << VARIABLE_FLAG_SHIFT)
#define VARIABLE_FLAG_SHIFT (10)
#define XOR        (/* BINARY */ 6 << 3)

sljit_s32 sub_00000001412EB320(Compiler_1412E8730* compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EB320
sljit_s32 sub_00000001412EA510(Compiler_1412E8730* compiler, sljit_u8 op_rm, sljit_u8 op_mr, sljit_u8 op_imm, sljit_u8 op_eax_imm, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EA510
sljit_s32 sub_00000001412EAAC0(Compiler_1412E8730* compiler, sljit_u8 op_rm, sljit_u8 op_mr, sljit_u8 op_imm, sljit_u8 op_eax_imm, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EAAC0
sljit_s32 sub_00000001412EB4D0(Compiler_1412E8730* compiler, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EB4D0
sljit_s32 sub_00000001412EAF90(Compiler_1412E8730* compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EAF90
sljit_s32 sub_00000001412EB720(Compiler_1412E8730* compiler, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EB720
sljit_s32 sub_00000001412EBD80(Compiler_1412E8730* compiler, sljit_u8 mode, sljit_s32 set_flags, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EBD80

#define ADD_r_rm 0x03
#define ADD_rm_r 0x01
#define ADD_EAX_i32 0x05
#define ADC_r_rm 0x13
#define ADC_rm_r 0x11
#define ADC_EAX_i32 0x15
#define SUB_r_rm 0x2b
#define SUB_rm_r 0x29
#define SUB_EAX_i32 0x2d
#define SBB_r_rm 0x1b
#define SBB_rm_r 0x19
#define SBB_EAX_i32 0x1d
#define AND_r_rm 0x23
#define AND_rm_r 0x21
#define AND_EAX_i32 0x25
#define OR_r_rm  0x0b
#define OR_rm_r  0x09
#define OR_EAX_i32 0x0d
#define XOR_r_rm 0x33
#define XOR_rm_r 0x31
#define XOR_EAX_i32 0x35

#define BINARY_OPCODE(op) op ## _r_rm, op ## _rm_r, op, op ## _EAX_i32

static __forceinline sljit_s32 emit_lea_binary(Compiler_1412E8730* compiler,
    sljit_s32 dst, sljit_sw dstw,
    sljit_s32 src1, sljit_sw src1w,
    sljit_s32 src2, sljit_sw src2w)
{
    sljit_u8* inst;
    sljit_s32 dst_r, done = 0;

    if (dst == src1 && dstw == src1w)
        return SLJIT_ERR_UNSUPPORTED;
    if (dst == src2 && dstw == src2w)
        return SLJIT_ERR_UNSUPPORTED;

    dst_r = FAST_IS_REG(dst) ? dst : TMP_REG1;

    if (FAST_IS_REG(src1)) {
        if (FAST_IS_REG(src2)) {
            inst = sub_00000001412E8D80(compiler, 1, dst_r, 0, SLJIT_MEM2(src1, src2), 0);
            FAIL_IF(!inst);
            *inst = LEA_r_m;
            done = 1;
        }
        if ((src2 & SLJIT_IMM) && (compiler->nMode32 || IS_HALFWORD(src2w))) {
            inst = sub_00000001412E8D80(compiler, 1, dst_r, 0, SLJIT_MEM1(src1), (sljit_s32)src2w);
            FAIL_IF(!inst);
            *inst = LEA_r_m;
            done = 1;
        }
    }
    else if (FAST_IS_REG(src2)) {
        if ((src1 & SLJIT_IMM) && (compiler->nMode32 || IS_HALFWORD(src1w))) {
            inst = sub_00000001412E8D80(compiler, 1, dst_r, 0, SLJIT_MEM1(src2), (sljit_s32)src1w);
            FAIL_IF(!inst);
            *inst = LEA_r_m;
            done = 1;
        }
    }

    if (done) {
        if (dst_r == TMP_REG1)
            return emit_mov(compiler, dst, dstw, TMP_REG1, 0);
        return SLJIT_SUCCESS;
    }
    return SLJIT_ERR_UNSUPPORTED;
}

// 0x00000001412EBF70
sljit_s32 sub_00000001412EBF70(Compiler_1412E8730* compiler, sljit_s32 op,
    sljit_s32 dst, sljit_sw dstw,
    sljit_s32 src1, sljit_sw src1w,
    sljit_s32 src2, sljit_sw src2w)
{
    if (compiler->nError)
        return compiler->nError;
    ADJUST_LOCAL_OFFSET(dst, dstw);
    ADJUST_LOCAL_OFFSET(src1, src1w);
    ADJUST_LOCAL_OFFSET(src2, src2w);

    compiler->nMode32 = op & SLJIT_I32_OP;

    if (dst == SLJIT_UNUSED && !HAS_FLAGS(op))
        return SLJIT_SUCCESS;

    switch (GET_OPCODE(op)) {
    case SLJIT_ADD:
        if (!HAS_FLAGS(op)) {
            if (sub_00000001412EB320(compiler, dst, dstw, src1, src1w, src2, src2w) != SLJIT_ERR_UNSUPPORTED)
                return compiler->nError;
        }
        return sub_00000001412EA510(compiler, BINARY_OPCODE(ADD),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_ADDC:
        return sub_00000001412EA510(compiler, BINARY_OPCODE(ADC),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_SUB:
        if (!HAS_FLAGS(op)) {
            if ((src2 & SLJIT_IMM) && emit_lea_binary(compiler, dst, dstw, src1, src1w, SLJIT_IMM, -src2w) != SLJIT_ERR_UNSUPPORTED)
                return compiler->nError;
        }

        if (dst == SLJIT_UNUSED)
            return sub_00000001412EB4D0(compiler, src1, src1w, src2, src2w);
        return sub_00000001412EAAC0(compiler, BINARY_OPCODE(SUB),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_SUBC:
        return sub_00000001412EAAC0(compiler, BINARY_OPCODE(SBB),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_MUL:
        return sub_00000001412EAF90(compiler, dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_AND:
        if (dst == SLJIT_UNUSED)
            return sub_00000001412EB720(compiler, src1, src1w, src2, src2w);
        return sub_00000001412EA510(compiler, BINARY_OPCODE(AND),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_OR:
        return sub_00000001412EA510(compiler, BINARY_OPCODE(OR),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_XOR:
        return sub_00000001412EA510(compiler, BINARY_OPCODE(XOR),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_SHL:
        return sub_00000001412EBD80(compiler, SHL, HAS_FLAGS(op),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_LSHR:
        return sub_00000001412EBD80(compiler, SHR, HAS_FLAGS(op),
            dst, dstw, src1, src1w, src2, src2w);
    case SLJIT_ASHR:
        return sub_00000001412EBD80(compiler, SAR, HAS_FLAGS(op),
            dst, dstw, src1, src1w, src2, src2w);
    }

    return SLJIT_SUCCESS;
}
