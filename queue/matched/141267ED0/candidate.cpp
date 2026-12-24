// sljit's x86-64 get_local_base (PCRE 8.4x bundle, BSD licence): loads the address of the local area plus
// offset into dst (LEA, or MOV when the offset is 0; a wide offset goes through TMP_REG1 and emit_lea_binary,
// 0x141266840). Every caller passes dstw 0, which the build folded into the body; this build inlined emit_load_imm64,
// emit_mov and the short emit_lea_binary call, so those are inline copies below.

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
int sub_0000000141263C50(Compiler_141263C50* pCompiler, int nReg, long long nImm);   // 0x0000000141263C50
int sub_0000000141264210(Compiler_141263C50* pCompiler, unsigned char nRex, unsigned char nOpcode, long long nImm);   // 0x0000000141264210
sljit_ub* sub_00000001412642A0(Compiler_141263C50* compiler, sljit_si size, sljit_si a, sljit_sw imma, sljit_si b, sljit_sw immb);   // 0x00000001412642A0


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
#define EMIT_MOV(compiler, dst, dstw, src, srcw) FAIL_IF(sub_0000000141264C50(compiler, dst, dstw, src, srcw))

static inline sljit_si emit_mov(Compiler_141263C50* compiler,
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

#define INC_SIZE(s)            (*inst++ = (s), compiler->nSize += (s))
#define REX_W        0x48

sljit_s32 sub_0000000141266840(Compiler_141263C50* compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141266840

static inline sljit_s32 emit_load_imm64(Compiler_141263C50* compiler, sljit_s32 reg, sljit_sw imm)
{
    sljit_u8 *inst;

    inst = (sljit_u8*)sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(compiler), 1 + 2 + sizeof(sljit_sw));
    FAIL_IF(!inst);
    INC_SIZE(2 + sizeof(sljit_sw));
    *inst++ = REX_W | ((reg_map[reg] <= 7) ? 0 : REX_B);
    *inst++ = MOV_r_i32 + (reg_map[reg] & 0x7);
    *(sljit_sw*)inst = imm;
    return SLJIT_SUCCESS;
}

static inline sljit_s32 emit_lea_binary(Compiler_141263C50* compiler,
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
            inst = sub_00000001412642A0(compiler, 1, dst_r, 0, SLJIT_MEM2(src1, src2), 0);
            FAIL_IF(!inst);
            *inst = LEA_r_m;
            done = 1;
        }
        if ((src2 & SLJIT_IMM) && (compiler->nMode32 || IS_HALFWORD(src2w))) {
            inst = sub_00000001412642A0(compiler, 1, dst_r, 0, SLJIT_MEM1(src1), (sljit_s32)src2w);
            FAIL_IF(!inst);
            *inst = LEA_r_m;
            done = 1;
        }
    }
    else if (FAST_IS_REG(src2)) {
        if ((src1 & SLJIT_IMM) && (compiler->nMode32 || IS_HALFWORD(src1w))) {
            inst = sub_00000001412642A0(compiler, 1, dst_r, 0, SLJIT_MEM1(src2), (sljit_s32)src1w);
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

// 0x0000000141267ED0
sljit_s32 sub_0000000141267ED0(Compiler_141263C50* compiler, sljit_s32 dst, sljit_sw dstw, sljit_sw offset)
{
    if (compiler->nError) return compiler->nError;

    compiler->nMode32 = 0;

    offset += compiler->nLocalSize;

    if (NOT_HALFWORD(offset)) {
        FAIL_IF(emit_load_imm64(compiler, TMP_REG1, offset));
        return sub_0000000141266840(compiler, dst, 0, SLJIT_SP, 0, TMP_REG1, 0);
    }

    if (offset != 0)
        return emit_lea_binary(compiler, dst, 0, SLJIT_SP, 0, SLJIT_IMM, offset);
    return emit_mov(compiler, dst, 0, SLJIT_SP, 0);
}
