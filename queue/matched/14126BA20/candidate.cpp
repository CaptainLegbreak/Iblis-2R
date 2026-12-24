// PCRE 8.3x JIT's read_char7_type (pcre_jit_compile.c, BSD licence): loads the character type of an
// ASCII subject character into TMP1, optionally skipping the rest of a UTF-8 sequence.

typedef int sljit_s32;
typedef long long sljit_sw;

struct Jump_1412679C0;
struct Compiler_1412679C0;
struct Node_141267930;
struct Context_141267930;
struct Context_14126A550;
struct Pool_141263620;

struct JumpView_14126BA20
{
    JumpView_14126BA20* pNext;              // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_141267930* pLabel;                 // 0x18
};

struct JumpList_14126BA20
{
    JumpView_14126BA20* jump;               // 0x00
    JumpList_14126BA20* next;               // 0x08
};

struct Common_14126BA20
{
    Compiler_1412679C0* compiler;           // 0x00
    char pad08[0x4c - 0x08];
    int start_used_ptr;                     // 0x4c
    int hit_start;                          // 0x50
    char pad54[0x88 - 0x54];
    int mode;                               // 0x88
    char pad8c[0xc8 - 0x8c];
    sljit_sw ctypes;                        // 0xc8
    char padd0[0xe8 - 0xd0];
    Node_141267930* partialmatchlabel;      // 0xe8
    char padf0[0x130 - 0xf0];
    JumpList_14126BA20* partialmatch;       // 0x130
};

int sub_0000000141267490(Compiler_1412679C0* pCompiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141267490
// iblis: differs this is sljit emit_op2 itself, which returns the error code and takes the compiler and word-sized offsets
Jump_1412679C0* sub_0000000141268050(Compiler_1412679C0* pCompiler, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141268050
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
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
    reinterpret_cast<JumpView_14126BA20*>(sub_0000000141268050(compiler, (type), (src1), (src1w), (src2), (src2w)))
#define LABEL() sub_0000000141267930(reinterpret_cast<Context_141267930*>(compiler))

static inline void sljit_set_label(JumpView_14126BA20* jump, Node_141267930* label)
{
    if (jump && label) {
        jump->nFlags &= ~JUMP_ADDR;
        jump->nFlags |= JUMP_LABEL;
        jump->pLabel = label;
    }
}

#define JUMP(type) reinterpret_cast<JumpView_14126BA20*>(sub_00000001412679C0(compiler, (type)))
#define JUMPTO(type, label) sljit_set_label(JUMP(type), (label))

static inline void add_jump(Compiler_1412679C0* compiler, JumpList_14126BA20** list, JumpView_14126BA20* jump)
{
    JumpList_14126BA20* list_item = 0;
    if (*(int*)compiler == 0)
        list_item = (JumpList_14126BA20*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(compiler), sizeof(JumpList_14126BA20));
    if (list_item)
    {
        list_item->next = *list;
        list_item->jump = jump;
        *list = list_item;
    }
}

#define JUMPHERE(jump) sljit_set_label((jump), LABEL())

extern const unsigned char g_00000001415ED470[];   // 0x00000001415ED470
#define PRIV_utf8_table4 g_00000001415ED470
#define TMP2 3
#define MOV_UCHAR 0x21
#define SLJIT_MOV_U8 0x21
#define SLJIT_LESS 2
typedef int BOOL;

// 0x000000014126BA20
void sub_000000014126BA20(Common_14126BA20* common, BOOL full_read)
{
    // Reads the precise character type of a character into TMP1, if the character
    // is less than 128. Otherwise it returns with zero. Does not check STR_END. The
    // full_read argument tells whether characters above max are accepted or not.
    Compiler_1412679C0* compiler = common->compiler;
    JumpView_14126BA20* jump;

    OP1(MOV_UCHAR, TMP2, 0, SLJIT_MEM1(STR_PTR), 0);
    OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, 1);

    OP1(SLJIT_MOV_U8, TMP1, 0, SLJIT_MEM1(TMP2), common->ctypes);

    if (full_read)
    {
        jump = CMP(SLJIT_LESS, TMP2, 0, SLJIT_IMM, 0xc0);
        OP1(SLJIT_MOV_U8, TMP2, 0, SLJIT_MEM1(TMP2), (sljit_sw)PRIV_utf8_table4 - 0xc0);
        OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, TMP2, 0);
        JUMPHERE(jump);
    }
}
