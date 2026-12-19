// sljit emit_shift_with_flags for x86-64: a shift that also sets the zero flag when asked,
// either by an or with zero for a zero shift count or by comparing the result with zero.

typedef int sljit_s32;
typedef long long sljit_sw;
typedef unsigned char sljit_u8;

struct Compiler_1412E8730
{
    sljit_s32 nError;                       // 0x00
    char pad04[0x80 - 0x04];
    sljit_s32 nMode32;                      // 0x80
};

#define SLJIT_IMM 0x40
#define FAST_IS_REG(r) ((r) <= 0x3f)
#define FAIL_IF(expr) do { if ((expr)) return compiler->nError; } while (0)

sljit_s32 sub_00000001412E9730(Compiler_1412E8730* compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E9730
sljit_s32 sub_00000001412EA510(Compiler_1412E8730* compiler, sljit_u8 op_rm, sljit_u8 op_mr, sljit_u8 op_imm, sljit_u8 op_eax_imm, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EA510
sljit_s32 sub_00000001412EB4D0(Compiler_1412E8730* compiler, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EB4D0
sljit_s32 sub_00000001412EB9A0(Compiler_1412E8730* compiler, sljit_u8 mode, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EB9A0

// 0x00000001412EBD80
sljit_s32 sub_00000001412EBD80(Compiler_1412E8730* compiler, sljit_u8 mode, sljit_s32 set_flags,
    sljit_s32 dst, sljit_sw dstw,
    sljit_s32 src1, sljit_sw src1w,
    sljit_s32 src2, sljit_sw src2w)
{
    /* The CPU does not set flags if the shift count is 0. */
    if (src2 & SLJIT_IMM) {
        if ((src2w & 0x3f) != 0 || (compiler->nMode32 && (src2w & 0x1f) != 0))
            return sub_00000001412EB9A0(compiler, mode, dst, dstw, src1, src1w, src2, src2w);
        if (!set_flags)
            return sub_00000001412E9730(compiler, dst, dstw, src1, src1w);
        /* OR dst, src, 0 */
        return sub_00000001412EA510(compiler, 0x0b, 0x09, 0x1 << 3, 0x0d,
            dst, dstw, src1, src1w, SLJIT_IMM, 0);
    }

    if (!set_flags)
        return sub_00000001412EB9A0(compiler, mode, dst, dstw, src1, src1w, src2, src2w);

    if (!FAST_IS_REG(dst))
        FAIL_IF(sub_00000001412EB4D0(compiler, src1, src1w, SLJIT_IMM, 0));

    FAIL_IF(sub_00000001412EB9A0(compiler, mode, dst, dstw, src1, src1w, src2, src2w));

    if (FAST_IS_REG(dst))
        return sub_00000001412EB4D0(compiler, dst, dstw, SLJIT_IMM, 0);
    return 0;
}
