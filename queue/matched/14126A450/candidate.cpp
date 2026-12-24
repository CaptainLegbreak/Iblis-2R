// PCRE 8.3x JIT's flush_stubs (pcre_jit_compile.c, BSD licence): for every stack-allocation stub, places a label on
// its entry jump, emits a fast call to the shared stack-allocation routine (queued on the common stackalloc list) and
// a jump back to the stub's return label, then empties the stub list. sljit_set_label is written out inline.

struct Pool_141263620;
struct Context_141267930;
struct Compiler_1412679C0;
struct Node_141267930;
struct Jump_1412679C0;

void* sub_0000000141263620(Pool_141263620* pPool, unsigned long long nSize);   // 0x0000000141263620
Node_141267930* sub_0000000141267930(Context_141267930* pContext);   // 0x0000000141267930
Jump_1412679C0* sub_00000001412679C0(Compiler_1412679C0* pCompiler,int nType);   // 0x00000001412679C0

struct Compiler_14126A450
{
    int nError;                             // 0x00
};

struct JumpDesc_14126A450
{
    void* pNext;                            // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_141267930* pLabel;                 // 0x18
};

struct JumpList_14126A450
{
    Jump_1412679C0* pJump;                  // 0x00
    JumpList_14126A450* pNext;              // 0x08
};

struct Stub_14126A450
{
    Jump_1412679C0* pStart;                 // 0x00
    Node_141267930* pQuit;                  // 0x08
    Stub_14126A450* pNext;                  // 0x10
};

struct Common_14126A450
{
    Compiler_14126A450* pCompiler;          // 0x00
    char pad08[0x110 - 0x08];
    Stub_14126A450* pStubs;                 // 0x110
    char pad118[0x160 - 0x118];
    JumpList_14126A450* pStackAlloc;        // 0x160
};

#define JUMP_LABEL          0x1
#define JUMP_ADDR           0x2
#define SLJIT_JUMP          24
#define SLJIT_FAST_CALL     25

static inline void set_label(Jump_1412679C0* jump, Node_141267930* label)
{
    if (jump && label) {
        JumpDesc_14126A450* p = (JumpDesc_14126A450*)jump;
        p->nFlags &= ~JUMP_ADDR;
        p->nFlags |= JUMP_LABEL;
        p->pLabel = label;
    }
}

static inline void add_jump(Compiler_14126A450* compiler, JumpList_14126A450** list, Jump_1412679C0* jump)
{
    if (compiler->nError)
        return;
    JumpList_14126A450* list_item = (JumpList_14126A450*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(compiler), sizeof(JumpList_14126A450));
    if (list_item) {
        list_item->pNext = *list;
        list_item->pJump = jump;
        *list = list_item;
    }
}

// 0x000000014126A450
void sub_000000014126A450(Common_14126A450* common)
{
    Compiler_14126A450* compiler = common->pCompiler;
    Stub_14126A450* list_item = common->pStubs;

    while (list_item) {
        set_label(list_item->pStart, sub_0000000141267930(reinterpret_cast<Context_141267930*>(compiler)));
        add_jump(compiler, &common->pStackAlloc, sub_00000001412679C0(reinterpret_cast<Compiler_1412679C0*>(compiler), SLJIT_FAST_CALL));
        set_label(sub_00000001412679C0(reinterpret_cast<Compiler_1412679C0*>(compiler), SLJIT_JUMP), list_item->pQuit);
        list_item = list_item->pNext;
    }
    common->pStubs = nullptr;
}
