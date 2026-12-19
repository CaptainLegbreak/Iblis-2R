// pcre_jit_compile copy_ovector: emits the copy of the matched offsets into the caller's ovector and the return value.

typedef int sljit_s32;
typedef long long sljit_sw;

struct Jump_1412EC4A0;
struct Compiler_1412EC4A0;
struct Node_1412EC410;
struct Context_1412EC410;
struct Context_1412EEEF0;
struct Pool_1412E8100;

struct JumpView_1412EF310
{
    JumpView_1412EF310* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_1412EC410* pLabel;                 // 0x18
};

struct JumpList_1412EF310
{
    JumpView_1412EF310* jump;               // 0x00
    JumpList_1412EF310* next;               // 0x08
};

struct Common_1412EF310
{
    Compiler_1412EC4A0* compiler;           // 0x00
    char pad08[0x3c - 0x08];
    int ovector_start;                      // 0x3c
    char pad40[0x4c - 0x40];
    int start_used_ptr;                     // 0x4c
    int hit_start;                          // 0x50
    char pad54[0x58 - 0x54];
    int mark_ptr;                           // 0x58
    char pad5c[0x88 - 0x5c];
    int mode;                               // 0x88
    char pad8c[0xe8 - 0x8c];
    Node_1412EC410* partialmatchlabel;      // 0xe8
    char padf0[0x130 - 0xf0];
    JumpList_1412EF310* partialmatch;       // 0x130
};

int sub_00000001412EBF70(Compiler_1412EC4A0* pCompiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EBF70
// iblis: differs this is sljit emit_op2 itself, which returns the error code and takes the compiler and word-sized offsets
Jump_1412EC4A0* sub_00000001412EC9F0(Context_1412EEEF0* pContext, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EC9F0
int sub_00000001412E9F00(Compiler_1412EC4A0* pCompiler, int nOp, int nDst, long long nDstw, int nSrc, long long nSrcw);   // 0x00000001412E9F00
void* sub_00000001412E8100(Pool_1412E8100* pPool, unsigned long long nSize);   // 0x00000001412E8100
Jump_1412EC4A0* sub_00000001412EC4A0(Compiler_1412EC4A0* pCompiler, int nType);   // 0x00000001412EC4A0
Node_1412EC410* sub_00000001412EC410(Context_1412EC410* pContext);   // 0x00000001412EC410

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

#define OP1(op, dst, dstw, src, srcw) sub_00000001412E9F00(compiler, (op), (dst), (dstw), (src), (srcw))
#define OP2(op, dst, dstw, src1, src1w, src2, src2w) \
    sub_00000001412EBF70(compiler, (op), (dst), (dstw), (src1), (src1w), (src2), (src2w))
#define CMP(type, src1, src1w, src2, src2w) \
    reinterpret_cast<JumpView_1412EF310*>(sub_00000001412EC9F0(reinterpret_cast<Context_1412EEEF0*>(compiler), (type), (src1), (src1w), (src2), (src2w)))
#define LABEL() sub_00000001412EC410(reinterpret_cast<Context_1412EC410*>(compiler))

static inline void sljit_set_label(JumpView_1412EF310* jump, Node_1412EC410* label)
{
    if (jump && label) {
        jump->nFlags &= ~JUMP_ADDR;
        jump->nFlags |= JUMP_LABEL;
        jump->pLabel = label;
    }
}

#define JUMP(type) reinterpret_cast<JumpView_1412EF310*>(sub_00000001412EC4A0(compiler, (type)))
#define JUMPTO(type, label) sljit_set_label(JUMP(type), (label))

static inline void add_jump(Compiler_1412EC4A0* compiler, JumpList_1412EF310** list, JumpView_1412EF310* jump)
{
    JumpList_1412EF310* list_item = 0;
    if (*(int*)compiler == 0)
        list_item = (JumpList_1412EF310*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(compiler), sizeof(JumpList_1412EF310));
    if (list_item)
    {
        list_item->next = *list;
        list_item->jump = jump;
        *list = list_item;
    }
}

#define JUMPHERE(jump) sljit_set_label((jump), LABEL())

struct Compiler_1412E8730;
int sub_00000001412EC870(Compiler_1412E8730* compiler, sljit_s32 dst, sljit_sw dstw, sljit_sw offset);   // 0x00000001412EC870

#define SLJIT_R0                    1
#define SLJIT_R1                    2
#define SLJIT_R2                    3
#define SLJIT_S0                    13
#define SLJIT_S1                    12
#define SLJIT_S2                    11
#define ARGUMENTS                   9
#define SLJIT_RETURN_REG            SLJIT_R0
#define SLJIT_MOV_S32               0x26
#define SLJIT_MOVU                  0x28
#define MOVU_S32                    0x2e
#define SLJIT_SUB                   0x62
#define SLJIT_SET_Z                 0x200
#define SLJIT_NOT_ZERO              1
#define OVECTOR_START               (common->ovector_start)
#define OVECTOR(i)                  (OVECTOR_START + (i) * (sljit_sw)sizeof(sljit_sw))
#define GET_LOCAL_BASE(dst, dstw, offset) \
    sub_00000001412EC870(reinterpret_cast<Compiler_1412E8730*>(compiler), (dst), (dstw), (offset))
#define CMPTO(type, src1, src1w, src2, src2w, label) sljit_set_label(CMP((type), (src1), (src1w), (src2), (src2w)), (label))

// 0x00000001412EF310
void sub_00000001412EF310(Common_1412EF310* common, int topbracket)
{
    Compiler_1412EC4A0* compiler = common->compiler;
    Node_1412EC410* loop;
    JumpView_1412EF310* early_quit;

    /* At this point we can freely use all registers. */
    OP1(SLJIT_MOV, SLJIT_S2, 0, SLJIT_MEM1(SLJIT_SP), OVECTOR(1));
    OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), OVECTOR(1), STR_PTR, 0);

    OP1(SLJIT_MOV, SLJIT_R0, 0, ARGUMENTS, 0);
    if (common->mark_ptr != 0)
        OP1(SLJIT_MOV, SLJIT_R2, 0, SLJIT_MEM1(SLJIT_SP), common->mark_ptr);
    OP1(SLJIT_MOV_S32, SLJIT_R1, 0, SLJIT_MEM1(SLJIT_R0), 0x48);
    if (common->mark_ptr != 0)
        OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_R0), 0x30, SLJIT_R2, 0);
    OP2(SLJIT_SUB, SLJIT_R2, 0, SLJIT_MEM1(SLJIT_R0), 0x20, SLJIT_IMM, sizeof(int));
    OP1(SLJIT_MOV, SLJIT_R0, 0, SLJIT_MEM1(SLJIT_R0), 0x10);
    GET_LOCAL_BASE(SLJIT_S0, 0, OVECTOR_START);
    /* Unlikely, but possible */
    early_quit = CMP(SLJIT_EQUAL, SLJIT_R1, 0, SLJIT_IMM, 0);
    loop = LABEL();
    OP2(SLJIT_SUB, SLJIT_S1, 0, SLJIT_MEM1(SLJIT_S0), 0, SLJIT_R0, 0);
    OP2(SLJIT_ADD, SLJIT_S0, 0, SLJIT_S0, 0, SLJIT_IMM, sizeof(sljit_sw));
    /* Copy the integer value to the output buffer */
    OP1(MOVU_S32, SLJIT_MEM1(SLJIT_R2), sizeof(int), SLJIT_S1, 0);
    OP2(SLJIT_SUB | SLJIT_SET_Z, SLJIT_R1, 0, SLJIT_R1, 0, SLJIT_IMM, 1);
    JUMPTO(SLJIT_NOT_ZERO, loop);
    JUMPHERE(early_quit);

    /* Calculate the return value, which is the maximum ovector value. */
    if (topbracket > 1)
    {
        GET_LOCAL_BASE(SLJIT_R0, 0, OVECTOR_START + topbracket * 2 * sizeof(sljit_sw));
        OP1(SLJIT_MOV, SLJIT_R1, 0, SLJIT_IMM, topbracket + 1);

        /* OVECTOR(0) is never equal to SLJIT_S2. */
        loop = LABEL();
        OP1(SLJIT_MOVU, SLJIT_R2, 0, SLJIT_MEM1(SLJIT_R0), -(2 * (sljit_sw)sizeof(sljit_sw)));
        OP2(SLJIT_SUB, SLJIT_R1, 0, SLJIT_R1, 0, SLJIT_IMM, 1);
        CMPTO(SLJIT_EQUAL, SLJIT_R2, 0, SLJIT_S2, 0, loop);
        OP1(SLJIT_MOV, SLJIT_RETURN_REG, 0, SLJIT_R1, 0);
    }
    else
        OP1(SLJIT_MOV, SLJIT_RETURN_REG, 0, SLJIT_IMM, 1);
}
