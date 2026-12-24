// pcre_jit_compile fast_forward_start_bits: emits the scan that skips characters not in the pattern's start bitmap.

typedef int sljit_s32;
typedef long long sljit_sw;

struct Jump_1412679C0;
struct Compiler_1412679C0;
struct Node_141267930;
struct Context_141267930;
struct Context_14126A550;
struct Pool_141263620;

struct JumpView_14126FEB0
{
    JumpView_14126FEB0* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_141267930* pLabel;                 // 0x18
};

struct JumpList_14126FEB0
{
    JumpView_14126FEB0* jump;               // 0x00
    JumpList_14126FEB0* next;               // 0x08
};

struct Common_14126FEB0
{
    Compiler_1412679C0* compiler;           // 0x00
    char pad08[0x4c - 0x08];
    int start_used_ptr;                     // 0x4c
    int hit_start;                          // 0x50
    int match_end_ptr;                      // 0x54
    char pad58[0x88 - 0x58];
    int mode;                               // 0x88
    char pad8c[0xe8 - 0x8c];
    Node_141267930* partialmatchlabel;      // 0xe8
    char padf0[0x130 - 0xf0];
    JumpList_14126FEB0* partialmatch;       // 0x130
    char pad138[0x1ac - 0x138];
    int utf;                                // 0x1ac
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
    reinterpret_cast<JumpView_14126FEB0*>(sub_0000000141268050(reinterpret_cast<Context_14126A550*>(compiler), (type), (src1), (src1w), (src2), (src2w)))
#define LABEL() sub_0000000141267930(reinterpret_cast<Context_141267930*>(compiler))

static inline void sljit_set_label(JumpView_14126FEB0* jump, Node_141267930* label)
{
    if (jump && label) {
        jump->nFlags &= ~JUMP_ADDR;
        jump->nFlags |= JUMP_LABEL;
        jump->pLabel = label;
    }
}

#define JUMP(type) reinterpret_cast<JumpView_14126FEB0*>(sub_00000001412679C0(compiler, (type)))
#define JUMPTO(type, label) sljit_set_label(JUMP(type), (label))

static inline void add_jump(Compiler_1412679C0* compiler, JumpList_14126FEB0** list, JumpView_14126FEB0* jump)
{
    JumpList_14126FEB0* list_item = 0;
    if (*(int*)compiler == 0)
        list_item = (JumpList_14126FEB0*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(compiler), sizeof(JumpList_14126FEB0));
    if (list_item)
    {
        list_item->next = *list;
        list_item->jump = jump;
        *list = list_item;
    }
}

#define JUMPHERE(jump) sljit_set_label((jump), LABEL())

int sub_0000000141271090(Common_14126FEB0* common, const unsigned char* bits, int nclass, int invert, JumpList_14126FEB0** backtracks);   // 0x0000000141271090
extern const unsigned char g_00000001415ED470[];   // 0x00000001415ED470

#define TMP2                        3
#define TMP3                        4
#define STR_END                     12
#define RETURN_ADDR                 5
#define SLJIT_UNUSED                0
#define SLJIT_MOV_U8                0x21
#define MOV_UCHAR                   SLJIT_MOV_U8
#define SLJIT_AND                   0x65
#define SLJIT_SHL                   0x68
#define SLJIT_LSHR                  0x69
#define SLJIT_SET_Z                 0x200
#define SLJIT_NOT_ZERO              1
#define SLJIT_LESS                  2
#define IN_UCHARS(x)                (x)
#define CMPTO(type, src1, src1w, src2, src2w, label) sljit_set_label(CMP((type), (src1), (src1w), (src2), (src2w)), (label))

static inline void set_jumps(JumpList_14126FEB0* list, Node_141267930* label)
{
    while (list)
    {
        /* sljit_set_label is clever enough to do nothing
        if either the jump or the label is NULL. */
        sljit_set_label(list->jump, label);
        list = list->next;
    }
}

// 0x000000014126FEB0
void sub_000000014126FEB0(Common_14126FEB0* common, const unsigned char* start_bits)
{
    Compiler_1412679C0* compiler = common->compiler;
    Node_141267930* start;
    JumpView_14126FEB0* quit;
    JumpView_14126FEB0* found = 0;
    JumpList_14126FEB0* matches = 0;

    if (common->match_end_ptr != 0)
    {
        OP1(SLJIT_MOV, RETURN_ADDR, 0, STR_END, 0);
        OP1(SLJIT_MOV, STR_END, 0, SLJIT_MEM1(SLJIT_SP), common->match_end_ptr);
    }

    start = LABEL();
    quit = CMP(SLJIT_GREATER_EQUAL, STR_PTR, 0, STR_END, 0);
    OP1(MOV_UCHAR, TMP1, 0, SLJIT_MEM1(STR_PTR), 0);
    if (common->utf)
        OP1(SLJIT_MOV, TMP3, 0, TMP1, 0);

    if (!sub_0000000141271090(common, start_bits, (start_bits[31] & 0x80) != 0, 1, &matches))
    {
        OP2(SLJIT_AND, TMP2, 0, TMP1, 0, SLJIT_IMM, 0x7);
        OP2(SLJIT_LSHR, TMP1, 0, TMP1, 0, SLJIT_IMM, 3);
        OP1(SLJIT_MOV_U8, TMP1, 0, SLJIT_MEM1(TMP1), (sljit_sw)start_bits);
        OP2(SLJIT_SHL, TMP2, 0, SLJIT_IMM, 1, TMP2, 0);
        OP2(SLJIT_AND | SLJIT_SET_Z, SLJIT_UNUSED, 0, TMP1, 0, TMP2, 0);
        found = JUMP(SLJIT_NOT_ZERO);
    }

    if (common->utf)
        OP1(SLJIT_MOV, TMP1, 0, TMP3, 0);
    OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
    if (common->utf)
    {
        CMPTO(SLJIT_LESS, TMP1, 0, SLJIT_IMM, 0xc0, start);
        OP1(SLJIT_MOV_U8, TMP1, 0, SLJIT_MEM1(TMP1), (sljit_sw)g_00000001415ED470 - 0xc0);
        OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, TMP1, 0);
    }
    JUMPTO(SLJIT_JUMP, start);
    if (found != 0)
        JUMPHERE(found);
    if (matches != 0)
        set_jumps(matches, LABEL());
    JUMPHERE(quit);

    if (common->match_end_ptr != 0)
        OP1(SLJIT_MOV, STR_END, 0, RETURN_ADDR, 0);
}
