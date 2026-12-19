// PCRE 8.3x JIT's flush_stubs (pcre_jit_compile.c, BSD licence): for every stack-allocation stub, places a label on
// its entry jump, emits a fast call to the shared stack-allocation routine (queued on the common stackalloc list) and
// a jump back to the stub's return label, then empties the stub list. sljit_set_label is written out inline.

struct Pool_1412E8100;
struct Context_1412EC410;
struct Compiler_1412EC4A0;
struct Node_1412EC410;
struct Jump_1412EC4A0;

void* sub_00000001412E8100(Pool_1412E8100* pPool, unsigned long long nSize);   // 0x00000001412E8100
Node_1412EC410* sub_00000001412EC410(Context_1412EC410* pContext);   // 0x00000001412EC410
Jump_1412EC4A0* sub_00000001412EC4A0(Compiler_1412EC4A0* pCompiler,int nType);   // 0x00000001412EC4A0

struct Compiler_1412EEDF0
{
    int nError;                             // 0x00
};

struct JumpDesc_1412EEDF0
{
    void* pNext;                            // 0x00
    unsigned long long nAddr;               // 0x08
    unsigned long long nFlags;              // 0x10
    Node_1412EC410* pLabel;                 // 0x18
};

struct JumpList_1412EEDF0
{
    Jump_1412EC4A0* pJump;                  // 0x00
    JumpList_1412EEDF0* pNext;              // 0x08
};

struct Stub_1412EEDF0
{
    Jump_1412EC4A0* pStart;                 // 0x00
    Node_1412EC410* pQuit;                  // 0x08
    Stub_1412EEDF0* pNext;                  // 0x10
};

struct Common_1412EEDF0
{
    Compiler_1412EEDF0* pCompiler;          // 0x00
    char pad08[0x110 - 0x08];
    Stub_1412EEDF0* pStubs;                 // 0x110
    char pad118[0x160 - 0x118];
    JumpList_1412EEDF0* pStackAlloc;        // 0x160
};

#define JUMP_LABEL          0x1
#define JUMP_ADDR           0x2
#define SLJIT_JUMP          24
#define SLJIT_FAST_CALL     25

static inline void set_label(Jump_1412EC4A0* jump, Node_1412EC410* label)
{
    if (jump && label) {
        JumpDesc_1412EEDF0* p = (JumpDesc_1412EEDF0*)jump;
        p->nFlags &= ~JUMP_ADDR;
        p->nFlags |= JUMP_LABEL;
        p->pLabel = label;
    }
}

static inline void add_jump(Compiler_1412EEDF0* compiler, JumpList_1412EEDF0** list, Jump_1412EC4A0* jump)
{
    if (compiler->nError)
        return;
    JumpList_1412EEDF0* list_item = (JumpList_1412EEDF0*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(compiler), sizeof(JumpList_1412EEDF0));
    if (list_item) {
        list_item->pNext = *list;
        list_item->pJump = jump;
        *list = list_item;
    }
}

// 0x00000001412EEDF0
void sub_00000001412EEDF0(Common_1412EEDF0* common)
{
    Compiler_1412EEDF0* compiler = common->pCompiler;
    Stub_1412EEDF0* list_item = common->pStubs;

    while (list_item) {
        set_label(list_item->pStart, sub_00000001412EC410(reinterpret_cast<Context_1412EC410*>(compiler)));
        add_jump(compiler, &common->pStackAlloc, sub_00000001412EC4A0(reinterpret_cast<Compiler_1412EC4A0*>(compiler), SLJIT_FAST_CALL));
        set_label(sub_00000001412EC4A0(reinterpret_cast<Compiler_1412EC4A0*>(compiler), SLJIT_JUMP), list_item->pQuit);
        list_item = list_item->pNext;
    }
    common->pStubs = nullptr;
}
