// PCRE 8.3x JIT's check_start_used_ptr (pcre_jit_compile.c, BSD licence): in partial matching modes, moves
// start_used_ptr down to STR_PTR when STR_PTR is lower (soft mode also replaces the -1 marker).

typedef int sljit_s32;
typedef long long sljit_sw;

struct Jump_1412679C0;
struct Compiler_1412679C0;
struct Node_141267930;
struct Context_141267930;
struct Context_14126A550;

struct JumpView_14126B000
{
    JumpView_14126B000* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_141267930* pLabel;                 // 0x18
};

struct Common_14126B000
{
    Compiler_1412679C0* compiler;           // 0x00
    char pad08[0x4c - 0x08];
    int start_used_ptr;                     // 0x4c
    char pad50[0x88 - 0x50];
    int mode;                               // 0x88
};

int sub_0000000141267490(Compiler_1412679C0* pCompiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141267490
// iblis: differs this is sljit emit_op2 itself, which returns the error code and takes the compiler and word-sized offsets
Jump_1412679C0* sub_0000000141268050(Context_14126A550* compiler, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141268050
int sub_0000000141265420(Compiler_1412679C0* pCompiler, int nOp, int nDst, long long nDstw, int nSrc, long long nSrcw);   // 0x0000000141265420
Node_141267930* sub_0000000141267930(Context_141267930* pContext);   // 0x0000000141267930

#define SLJIT_IMM                   0x40
#define SLJIT_MEM1(r)               (0x80 | (r))
#define SLJIT_SP                    14
#define TMP1                        1
#define STR_PTR                     13
#define SLJIT_MOV                   0x20
#define SLJIT_ADD                   0x60
#define SLJIT_LESS_EQUAL            5
#define JIT_PARTIAL_SOFT_COMPILE    1
#define JIT_PARTIAL_HARD_COMPILE    2
#define JUMP_LABEL                  0x1
#define JUMP_ADDR                   0x2

#define OP1(op, dst, dstw, src, srcw) sub_0000000141265420(compiler, (op), (dst), (dstw), (src), (srcw))
#define OP2(op, dst, dstw, src1, src1w, src2, src2w) \
    sub_0000000141267490(compiler, (op), (dst), (dstw), (src1), (src1w), (src2), (src2w))
#define CMP(type, src1, src1w, src2, src2w) \
    reinterpret_cast<JumpView_14126B000*>(sub_0000000141268050((Context_14126A550*)compiler, (type), (src1), (src1w), (src2), (src2w)))
#define LABEL() sub_0000000141267930(reinterpret_cast<Context_141267930*>(compiler))

static inline void sljit_set_label(JumpView_14126B000* jump, Node_141267930* label)
{
    if (jump && label) {
        jump->nFlags &= ~JUMP_ADDR;
        jump->nFlags |= JUMP_LABEL;
        jump->pLabel = label;
    }
}

#define JUMPHERE(jump) sljit_set_label((jump), LABEL())

// 0x000000014126B000
void sub_000000014126B000(Common_14126B000* common)
{
    Compiler_1412679C0* compiler = common->compiler;
    JumpView_14126B000* jump;

    if (common->mode == JIT_PARTIAL_SOFT_COMPILE)
    {
        OP2(SLJIT_ADD, TMP1, 0, SLJIT_MEM1(SLJIT_SP), common->start_used_ptr, SLJIT_IMM, 1);
        jump = CMP(SLJIT_LESS_EQUAL, TMP1, 0, STR_PTR, 0);
        OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), common->start_used_ptr, STR_PTR, 0);
        JUMPHERE(jump);
    }
    else if (common->mode == JIT_PARTIAL_HARD_COMPILE)
    {
        jump = CMP(SLJIT_LESS_EQUAL, SLJIT_MEM1(SLJIT_SP), common->start_used_ptr, STR_PTR, 0);
        OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), common->start_used_ptr, STR_PTR, 0);
        JUMPHERE(jump);
    }
}
