// 0x0000000140ED8610  creates a kind-6 node for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct Context_140ED8610
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140ED8610
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140ED8610* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140ED8610
{
    char pad0x00[0x20];
    Context_140ED8610* pContext;    // 0x20
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141668D78[];   // 0x0000000141668D78
void sub_0000000140ED8DA0(void* pBody);   // 0x0000000140ED8DA0
struct Owner_14077BC90;
void sub_000000014077BC90(Owner_14077BC90* pOwner, unsigned long long nValue);   // 0x000000014077BC90

inline Node_140ED8610* Construct_140ED8610(Node_140ED8610* pNode, Context_140ED8610* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_0000000141645A60;
    pNode->nKind = 6;
    pNode->nIndex = -1;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->pName = pName;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_0000000141668D78;
    sub_0000000140ED8DA0(pNode->body);
    pNode->pExtra = nullptr;
    return pNode;
}

// 0x0000000140ED8610
Node_140ED8610* sub_0000000140ED8610(Owner_140ED8610* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xC8, 8, 0) : sub_0000000140771E50(0xC8, 8, 0);
    Node_140ED8610* pNode = pMemory ? Construct_140ED8610((Node_140ED8610*)pMemory, pOwner->pContext, pName, pSource) : nullptr;
    sub_000000014077BC90((Owner_14077BC90*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
