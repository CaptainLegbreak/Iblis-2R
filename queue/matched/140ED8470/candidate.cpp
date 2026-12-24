// 0x0000000140ED8470  creates the member "DefaultValueB2" (kind 4) for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

struct Context_140ED8470
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140ED8470
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140ED8470* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140ED8470
{
    char pad0x00[0x20];
    Context_140ED8470* pContext;    // 0x20
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_00000001416C2FB8[];   // 0x00000001416C2FB8
extern const char g_00000001416C2638[];   // 0x00000001416C2638
void sub_0000000140ED8EE0(void* pBody);   // 0x0000000140ED8EE0
// iblis: differs the definition's other two parameters are never read and nothing is passed for them here
struct Owner_14077BC90;
void sub_000000014077BC90(Owner_14077BC90* pOwner, unsigned long long nValue);   // 0x000000014077BC90

inline Node_140ED8470* Construct_140ED8470(Node_140ED8470* pNode, Context_140ED8470* pContext, void* pSource)
{
    pNode->pVtbl = g_0000000141645A60;
    pNode->nKind = 4;
    pNode->pName = (void*)g_00000001416C2FB8;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_00000001416C2638;
    Node_140ED8470* const& pNode_2 = pNode;
    sub_0000000140ED8EE0(pNode_2->body);
    pNode_2->pExtra = nullptr;
    return pNode_2;
}

// 0x0000000140ED8470
Node_140ED8470* sub_0000000140ED8470(Owner_140ED8470* pOwner, void* pUnused, void* pSource)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xC0, 8, 0) : sub_0000000140771E50(0xC0, 8, 0);
    Node_140ED8470* pNode = pMemory ? Construct_140ED8470((Node_140ED8470*)pMemory, pOwner->pContext, pSource) : nullptr;
    sub_000000014077BC90((Owner_14077BC90*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
