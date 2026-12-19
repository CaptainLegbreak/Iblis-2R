// pcre_jit_compile search_requested_char: emits the scan for the required character ahead of the match.

typedef int sljit_s32;
typedef long long sljit_sw;

struct Jump_1412EC4A0;
struct Compiler_1412EC4A0;
struct Node_1412EC410;
struct Context_1412EC410;
struct Context_1412EEEF0;
struct Pool_1412E8100;

struct JumpView_1412F4ED0
{
    JumpView_1412F4ED0* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_1412EC410* pLabel;                 // 0x18
};

struct JumpList_1412F4ED0
{
    JumpView_1412F4ED0* jump;               // 0x00
    JumpList_1412F4ED0* next;               // 0x08
};

struct Common_1412F4ED0
{
    Compiler_1412EC4A0* compiler;           // 0x00
    char pad08[0x44 - 0x08];
    int req_char_ptr;                       // 0x44
    char pad48[0x4c - 0x48];
    int start_used_ptr;                     // 0x4c
    int hit_start;                          // 0x50
    char pad54[0x78 - 0x54];
    const unsigned char* fcc;               // 0x78
    char pad80[0x88 - 0x80];
    int mode;                               // 0x88
    char pad8c[0xe8 - 0x8c];
    Node_1412EC410* partialmatchlabel;      // 0xe8
    char padf0[0x130 - 0xf0];
    JumpList_1412F4ED0* partialmatch;       // 0x130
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
    reinterpret_cast<JumpView_1412F4ED0*>(sub_00000001412EC9F0(reinterpret_cast<Context_1412EEEF0*>(compiler), (type), (src1), (src1w), (src2), (src2w)))
#define LABEL() sub_00000001412EC410(reinterpret_cast<Context_1412EC410*>(compiler))

static inline void sljit_set_label(JumpView_1412F4ED0* jump, Node_1412EC410* label)
{
    if (jump && label) {
        jump->nFlags &= ~JUMP_ADDR;
        jump->nFlags |= JUMP_LABEL;
        jump->pLabel = label;
    }
}

#define JUMP(type) reinterpret_cast<JumpView_1412F4ED0*>(sub_00000001412EC4A0(compiler, (type)))
#define JUMPTO(type, label) sljit_set_label(JUMP(type), (label))

static inline void add_jump(Compiler_1412EC4A0* compiler, JumpList_1412F4ED0** list, JumpView_1412F4ED0* jump)
{
    JumpList_1412F4ED0* list_item = 0;
    if (*(int*)compiler == 0)
        list_item = (JumpList_1412F4ED0*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(compiler), sizeof(JumpList_1412F4ED0));
    if (list_item)
    {
        list_item->next = *list;
        list_item->jump = jump;
        *list = list_item;
    }
}

#define JUMPHERE(jump) sljit_set_label((jump), LABEL())

#define TMP2                        3
#define STR_END                     12
#define SLJIT_MOV_U8                0x21
#define MOV_UCHAR                   SLJIT_MOV_U8
#define SLJIT_OR                    0x66
#define SLJIT_LESS                  2
#define REQ_BYTE_MAX                1000
#define IN_UCHARS(x)                (x)

static inline int is_powerof2(unsigned int value)
{
    return (value & (value - 1)) == 0;
}

// 0x00000001412F4ED0
JumpView_1412F4ED0* sub_00000001412F4ED0(Common_1412F4ED0* common, unsigned char req_char, int caseless, int has_firstchar)
{
    Compiler_1412EC4A0* compiler = common->compiler;
    Node_1412EC410* loop;
    JumpView_1412F4ED0* toolong;
    JumpView_1412F4ED0* alreadyfound;
    JumpView_1412F4ED0* found;
    JumpView_1412F4ED0* foundoc = 0;
    JumpView_1412F4ED0* notfound;
    unsigned int oc, bit;

    OP1(SLJIT_MOV, TMP2, 0, SLJIT_MEM1(SLJIT_SP), common->req_char_ptr);
    OP2(SLJIT_ADD, TMP1, 0, STR_PTR, 0, SLJIT_IMM, REQ_BYTE_MAX);
    toolong = CMP(SLJIT_LESS, TMP1, 0, STR_END, 0);
    alreadyfound = CMP(SLJIT_LESS, STR_PTR, 0, TMP2, 0);

    if (has_firstchar)
        OP2(SLJIT_ADD, TMP1, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
    else
        OP1(SLJIT_MOV, TMP1, 0, STR_PTR, 0);

    loop = LABEL();
    notfound = CMP(SLJIT_GREATER_EQUAL, TMP1, 0, STR_END, 0);

    OP1(MOV_UCHAR, TMP2, 0, SLJIT_MEM1(TMP1), 0);
    oc = req_char;
    if (caseless)
        oc = common->fcc[req_char];
    if (req_char == oc)
        found = CMP(SLJIT_EQUAL, TMP2, 0, SLJIT_IMM, req_char);
    else
    {
        bit = req_char ^ oc;
        if (is_powerof2(bit))
        {
            OP2(SLJIT_OR, TMP2, 0, TMP2, 0, SLJIT_IMM, bit);
            found = CMP(SLJIT_EQUAL, TMP2, 0, SLJIT_IMM, req_char | bit);
        }
        else
        {
            found = CMP(SLJIT_EQUAL, TMP2, 0, SLJIT_IMM, req_char);
            foundoc = CMP(SLJIT_EQUAL, TMP2, 0, SLJIT_IMM, oc);
        }
    }
    OP2(SLJIT_ADD, TMP1, 0, TMP1, 0, SLJIT_IMM, IN_UCHARS(1));
    JUMPTO(SLJIT_JUMP, loop);

    JUMPHERE(found);
    if (foundoc)
        JUMPHERE(foundoc);
    OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), common->req_char_ptr, TMP1, 0);
    JUMPHERE(alreadyfound);
    JUMPHERE(toolong);
    return notfound;
}
