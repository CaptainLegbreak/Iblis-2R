// sljit emit_cmov_generic (sljitLir.c 8.44, BSD licence): a conditional move done as a jump over a plain mov,
// for CPUs without cmov.

struct Jump_1412EC4A0;
struct Compiler_1412EC4A0;
struct Node_1412EC410;
struct Context_1412EC410;

struct JumpView_1412E8180
{
    JumpView_1412E8180* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_1412EC410* pLabel;                 // 0x18
};

Jump_1412EC4A0* sub_00000001412EC4A0(Compiler_1412EC4A0* pCompiler, int nType);   // 0x00000001412EC4A0
int sub_00000001412E9F00(Compiler_1412EC4A0* pCompiler, int nOp, int nDst, long long nDstw, int nSrc, long long nSrcw);   // 0x00000001412E9F00
Node_1412EC410* sub_00000001412EC410(Context_1412EC410* pContext);   // 0x00000001412EC410

#define SLJIT_I32_OP    0x100
#define SLJIT_MOV       0x20
#define SLJIT_MOV32     0x126
#define JUMP_LABEL      0x1
#define JUMP_ADDR       0x2

// 0x00000001412E8180
int sub_00000001412E8180(Compiler_1412EC4A0* compiler, int type, int dst_reg, int src, long long srcw)
{
    Node_1412EC410* label;
    JumpView_1412E8180* jump;
    int op = (dst_reg & SLJIT_I32_OP) ? SLJIT_MOV32 : SLJIT_MOV;

    jump = reinterpret_cast<JumpView_1412E8180*>(sub_00000001412EC4A0(compiler, type ^ 0x1));
    if (!jump)
        return *(int*)compiler;

    if (sub_00000001412E9F00(compiler, op, dst_reg & ~SLJIT_I32_OP, 0, src, srcw))
        return *(int*)compiler;

    label = sub_00000001412EC410(reinterpret_cast<Context_1412EC410*>(compiler));
    if (!label)
        return *(int*)compiler;

    jump->nFlags &= ~JUMP_ADDR;
    jump->nFlags |= JUMP_LABEL;
    jump->pLabel = label;
    return 0;
}
