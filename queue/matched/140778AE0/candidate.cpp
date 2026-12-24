// 0x0000000140778AE0  creates a kind-0x8000000B node for the owner's context with an empty body and registers it.

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs this unit's own types for the same values

struct Context_140E82C00
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Link_140778AE0
{
    void* pNext;                    // 0x00
    void* pPrev;                    // 0x08
};

struct Body_140778AE0
{
    int nCount;                     // 0x00
    void* aSlots[8];                // 0x08
    void* pExtra;                   // 0x48
    int nFlags;                     // 0x50
    void* pFirst;                   // 0x58
    Link_140778AE0* pHead;          // 0x60
    void* pUnk68;                   // 0x68
    void* pTail;                    // 0x70
    void* pLast;                    // 0x78
    Link_140778AE0 tSentinel;       // 0x80
};

struct Node_140778AE0
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140E82C00* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    Body_140778AE0 tBody;           // 0x40
};

struct Owner_140E82C00
{
    char pad0x00[0x20];
    Context_140E82C00* pContext;    // 0x20
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141668D38[];   // 0x0000000141668D38
struct Owner_14077BC90;
void sub_000000014077BC90(Owner_14077BC90* pOwner, unsigned long long nValue);   // 0x000000014077BC90

inline Node_140778AE0* Construct_140778AE0(Node_140778AE0* pNode, Context_140E82C00* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_0000000141645A60;
    pNode->nKind = (int)0x8000000B;
    pNode->pSource = pSource;
    pNode->pBody = &pNode->tBody;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pName = pName;
    void* pRoot = pContext ? pContext->pRoot : nullptr;
    Body_140778AE0* pBody = &pNode->tBody;
    pNode->pVtbl = g_0000000141668D38;
    pBody->pExtra = nullptr;
    _ReadWriteBarrier();
    pBody->pHead = &pBody->tSentinel;
    pBody->pHead->pNext = nullptr;
    pBody->pHead->pPrev = nullptr;
    pNode->pRoot = pRoot;
    pBody->nCount = 0;
    for (int i = 0; i < 8; ++i)
        pBody->aSlots[i] = nullptr;
    pBody->nFlags = 0;
    pBody->pFirst = nullptr;
    pBody->pTail = nullptr;
    pBody->pLast = nullptr;
    pNode->tBody.pExtra = nullptr;
    return pNode;
}

// 0x0000000140778AE0
Node_140778AE0* sub_0000000140778AE0(Owner_140E82C00* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xD0, 8, 0) : sub_0000000140771E50(0xD0, 8, 0);
    Node_140778AE0* pNode = pMemory ? Construct_140778AE0((Node_140778AE0*)pMemory, pOwner->pContext, pName, pSource) : nullptr;
    sub_000000014077BC90((Owner_14077BC90*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
