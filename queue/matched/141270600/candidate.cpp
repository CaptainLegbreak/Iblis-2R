// pcre_jit_compile do_revertframes: emits the helper that restores saved frame slots from the backtrack stack.

typedef int sljit_s32;
typedef long long sljit_sw;

struct Jump_1412679C0;
struct Compiler_1412679C0;
struct Compiler_141263C50;
struct Node_141267930;
struct Context_141267930;
struct Context_14126A550;
struct Pool_141263620;

struct JumpView_141270600
{
    JumpView_141270600* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_141267930* pLabel;                 // 0x18
};

struct JumpList_141270600
{
    JumpView_141270600* jump;               // 0x00
    JumpList_141270600* next;               // 0x08
};

struct Common_141270600
{
    Compiler_1412679C0* compiler;           // 0x00
    char pad08[0x4c - 0x08];
    int start_used_ptr;                     // 0x4c
    int hit_start;                          // 0x50
    char pad54[0x88 - 0x54];
    int mode;                               // 0x88
    char pad8c[0xe8 - 0x8c];
    Node_141267930* partialmatchlabel;      // 0xe8
    char padf0[0x130 - 0xf0];
    JumpList_141270600* partialmatch;       // 0x130
};

int sub_0000000141267490(Compiler_1412679C0* pCompiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141267490
// iblis: differs this is sljit emit_op2 itself, which returns the error code and takes the compiler and word-sized offsets
Jump_1412679C0* sub_0000000141268050(Context_14126A550* pContext, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141268050
int sub_0000000141265420(Compiler_1412679C0* pCompiler, int nOp, int nDst, long long nDstw, int nSrc, long long nSrcw);   // 0x0000000141265420
void* sub_0000000141263620(Pool_141263620* pPool, unsigned long long nSize);   // 0x0000000141263620
Jump_1412679C0* sub_00000001412679C0(Compiler_1412679C0* pCompiler, int nType);   // 0x00000001412679C0
Node_141267930* sub_0000000141267930(Context_141267930* pContext);   // 0x0000000141267930

#define SLJIT_IMM                   0x40
#define SLJIT_MEM1(r)               (0x80 | (r))
#define SLJIT_SP                    14
#define TMP1                        1
#define STR_PTR                     13
#define SLJIT_MOV                   0x20
#define SLJIT_ADD                   0x60
#define SLJIT_EQUAL                 0
#define SLJIT_GREATER_EQUAL         3
#define SLJIT_JUMP                  24
#define JIT_COMPILE                 0
#define JIT_PARTIAL_SOFT_COMPILE    1
#define JIT_PARTIAL_HARD_COMPILE    2
#define JUMP_LABEL                  0x1
#define JUMP_ADDR                   0x2

#define OP1(op, dst, dstw, src, srcw) sub_0000000141265420(compiler, (op), (dst), (dstw), (src), (srcw))
#define OP2(op, dst, dstw, src1, src1w, src2, src2w) \
    sub_0000000141267490(compiler, (op), (dst), (dstw), (src1), (src1w), (src2), (src2w))
#define CMP(type, src1, src1w, src2, src2w) \
    reinterpret_cast<JumpView_141270600*>(sub_0000000141268050(reinterpret_cast<Context_14126A550*>(compiler), (type), (src1), (src1w), (src2), (src2w)))
#define LABEL() sub_0000000141267930(reinterpret_cast<Context_141267930*>(compiler))

static inline void sljit_set_label(JumpView_141270600* jump, Node_141267930* label)
{
    if (jump && label) {
        jump->nFlags &= ~JUMP_ADDR;
        jump->nFlags |= JUMP_LABEL;
        jump->pLabel = label;
    }
}

#define JUMP(type) reinterpret_cast<JumpView_141270600*>(sub_00000001412679C0(compiler, (type)))
#define JUMPTO(type, label) sljit_set_label(JUMP(type), (label))

static inline void add_jump(Compiler_1412679C0* compiler, JumpList_141270600** list, JumpView_141270600* jump)
{
    JumpList_141270600* list_item = 0;
    if (*(int*)compiler == 0)
        list_item = (JumpList_141270600*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(compiler), sizeof(JumpList_141270600));
    if (list_item)
    {
        list_item->next = *list;
        list_item->jump = jump;
        *list = list_item;
    }
}

#define JUMPHERE(jump) sljit_set_label((jump), LABEL())

int sub_00000001412647F0(Compiler_141263C50* compiler, sljit_s32 dst);   // 0x00000001412647F0
int sub_0000000141264910(Compiler_141263C50* compiler, sljit_s32 src, sljit_sw srcw);   // 0x0000000141264910
int sub_0000000141267ED0(Compiler_141263C50* compiler, sljit_s32 dst, sljit_sw dstw, sljit_sw offset);   // 0x0000000141267ED0

#define TMP2                        3
#define TMP3                        4
#define STACK_TOP                   2
#define RETURN_ADDR                 5
#define SLJIT_SUB                   0x62
#define SLJIT_NEG                   0x31
#define SLJIT_NOT_EQUAL             1
#define SLJIT_SIG_LESS_EQUAL        9
#define GET_LOCAL_BASE(dst, dstw, offset) sub_0000000141267ED0(reinterpret_cast<Compiler_141263C50*>(compiler), (dst), (dstw), (offset))

// 0x0000000141270600
void sub_0000000141270600(Common_141270600* common)
{
    Compiler_1412679C0* compiler = common->compiler;
    JumpView_141270600* jump;
    Node_141267930* mainloop;

    sub_00000001412647F0(reinterpret_cast<Compiler_141263C50*>(compiler), RETURN_ADDR);
    OP1(SLJIT_MOV, TMP3, 0, STACK_TOP, 0);
    GET_LOCAL_BASE(TMP1, 0, 0);

    /* Drop frames until we reach STACK_TOP. */
    mainloop = LABEL();
    OP1(SLJIT_MOV, TMP2, 0, SLJIT_MEM1(STACK_TOP), -8);
    jump = CMP(SLJIT_SIG_LESS_EQUAL, TMP2, 0, SLJIT_IMM, 0);

    OP2(SLJIT_ADD, TMP2, 0, TMP2, 0, TMP1, 0);
    OP1(SLJIT_MOV, SLJIT_MEM1(TMP2), 0, SLJIT_MEM1(STACK_TOP), -2 * 8);
    OP1(SLJIT_MOV, SLJIT_MEM1(TMP2), 8, SLJIT_MEM1(STACK_TOP), -3 * 8);
    OP2(SLJIT_SUB, STACK_TOP, 0, STACK_TOP, 0, SLJIT_IMM, 3 * 8);
    JUMPTO(SLJIT_JUMP, mainloop);

    JUMPHERE(jump);
    jump = CMP(SLJIT_NOT_EQUAL, TMP2, 0, SLJIT_IMM, 0);
    /* End of dropping frames. */
    OP1(SLJIT_MOV, STACK_TOP, 0, TMP3, 0);
    sub_0000000141264910(reinterpret_cast<Compiler_141263C50*>(compiler), RETURN_ADDR, 0);

    JUMPHERE(jump);
    OP1(SLJIT_NEG, TMP2, 0, TMP2, 0);
    OP2(SLJIT_ADD, TMP2, 0, TMP2, 0, TMP1, 0);
    OP1(SLJIT_MOV, SLJIT_MEM1(TMP2), 0, SLJIT_MEM1(STACK_TOP), -2 * 8);
    OP2(SLJIT_SUB, STACK_TOP, 0, STACK_TOP, 0, SLJIT_IMM, 2 * 8);
    JUMPTO(SLJIT_JUMP, mainloop);
}
