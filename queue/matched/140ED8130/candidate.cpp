// 0x0000000140ED8130  creates a kind-0x12 node for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct Context_140ED8130
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140ED8130
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140ED8130* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140ED8130
{
    char pad0x00[0x20];
    Context_140ED8130* pContext;    // 0x20
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_00000001416C3350[];   // 0x00000001416C3350
struct sub_0000000140EE7C80_Object;
void sub_0000000140ED8F80(sub_0000000140EE7C80_Object* pBody);   // 0x0000000140ED8F80
struct Owner_14077BC90;
void sub_000000014077BC90(Owner_14077BC90* pOwner, unsigned long long nValue);   // 0x000000014077BC90

inline Node_140ED8130* Construct_140ED8130(Node_140ED8130* pNode, Context_140ED8130* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_0000000141645A60;
    pNode->nKind = 0x12;
    pNode->nIndex = -1;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->pName = pName;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_00000001416C3350;
    sub_0000000140ED8F80((sub_0000000140EE7C80_Object*)pNode->body);
    pNode->pExtra = nullptr;
    return pNode;
}

// 0x0000000140ED8130
Node_140ED8130* sub_0000000140ED8130(Owner_140ED8130* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xE8, 8, 0) : sub_0000000140771E50(0xE8, 8, 0);
    Node_140ED8130* pNode = pMemory ? Construct_140ED8130((Node_140ED8130*)pMemory, pOwner->pContext, pName, pSource) : nullptr;
    sub_000000014077BC90((Owner_14077BC90*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
