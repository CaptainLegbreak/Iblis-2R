// 0x00000001407E9D10  creates a kind-7 node for the owner's context with an empty body and registers it.

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs this unit's own types for the same values

struct Context_140F06F30
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Link_1407E9D10
{
    void* pNext;                    // 0x00
    void* pPrev;                    // 0x08
};

struct Body_1407E9D10
{
    int nCount;                     // 0x00
    void* aSlots[8];                // 0x08
    void* pExtra;                   // 0x48
    int nFlags;                     // 0x50
    void* pFirst;                   // 0x58
    Link_1407E9D10* pHead;          // 0x60
    void* aUnk68[2];                // 0x68
    Link_1407E9D10 tSentinel;       // 0x78
};

struct Node_1407E9D10
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140F06F30* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    Body_1407E9D10 tBody;           // 0x40
};

struct Owner_140F06F30
{
    char pad0x00[0x20];
    Context_140F06F30* pContext;    // 0x20
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue);   // 0x00000001407ECDB0

inline Node_1407E9D10* Construct_1407E9D10(Node_1407E9D10* pNode, Context_140F06F30* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_00000001417320E0;
    pNode->nKind = 7;
    pNode->pSource = pSource;
    pNode->pBody = &pNode->tBody;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pName = pName;
    void* pRoot = pContext ? pContext->pRoot : nullptr;
    Body_1407E9D10* pBody = &pNode->tBody;
    pNode->pVtbl = g_0000000141755EA8;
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
    pNode->tBody.pExtra = nullptr;
    return pNode;
}

// 0x00000001407E9D10
Node_1407E9D10* sub_00000001407E9D10(Owner_140F06F30* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC8, 8, 0) : sub_00000001407E2F70(0xC8, 8, 0);
    Node_1407E9D10* pNode = pMemory ? Construct_1407E9D10((Node_1407E9D10*)pMemory, pOwner->pContext, pName, pSource) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
