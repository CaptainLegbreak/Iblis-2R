// sljit emit_cmov_generic (sljitLir.c 8.44, BSD licence): a conditional move done as a jump over a plain mov,
// for CPUs without cmov.

struct Jump_1412679C0;
struct Compiler_1412679C0;
struct Node_141267930;
struct Context_141267930;

struct JumpView_1412636A0
{
    JumpView_1412636A0* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_141267930* pLabel;                 // 0x18
};

Jump_1412679C0* sub_00000001412679C0(Compiler_1412679C0* pCompiler, int nType);   // 0x00000001412679C0
int sub_0000000141265420(Compiler_1412679C0* pCompiler, int nOp, int nDst, long long nDstw, int nSrc, long long nSrcw);   // 0x0000000141265420
Node_141267930* sub_0000000141267930(Context_141267930* pContext);   // 0x0000000141267930

#define SLJIT_I32_OP    0x100
#define SLJIT_MOV       0x20
#define SLJIT_MOV32     0x126
#define JUMP_LABEL      0x1
#define JUMP_ADDR       0x2

// 0x00000001412636A0
int sub_00000001412636A0(Compiler_1412679C0* compiler, int type, int dst_reg, int src, long long srcw)
{
    Node_141267930* label;
    JumpView_1412636A0* jump;
    int op = (dst_reg & SLJIT_I32_OP) ? SLJIT_MOV32 : SLJIT_MOV;

    jump = reinterpret_cast<JumpView_1412636A0*>(sub_00000001412679C0(compiler, type ^ 0x1));
    if (!jump)
        return *(int*)compiler;

    if (sub_0000000141265420(compiler, op, dst_reg & ~SLJIT_I32_OP, 0, src, srcw))
        return *(int*)compiler;

    label = sub_0000000141267930(reinterpret_cast<Context_141267930*>(compiler));
    if (!label)
        return *(int*)compiler;

    jump->nFlags &= ~JUMP_ADDR;
    jump->nFlags |= JUMP_LABEL;
    jump->pLabel = label;
    return 0;
}
