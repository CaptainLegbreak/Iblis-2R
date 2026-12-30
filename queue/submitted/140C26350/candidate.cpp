extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nCompare);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
struct AllocatorVTable
{
    void* pfnSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    AllocatorVTable* vtable;
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

// The reference counts of a shared object.
class RefCount_1400869B0
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }
    void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};
struct SharedPtr_140C26350
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    void Init()
    {
        pObject = nullptr;
        pRep = nullptr;
    }
};

// What a sprite is drawn with, as far as its hash needs it.
struct CelContext_140C26350
{
    char pad00[8];
    unsigned char nFlags;                   // 0x08
    char pad09[3];
    int nUnitType;                          // 0x0C
    int nClass;                             // 0x10
    char pad14[4];
    int nToken;                             // 0x18
    int nMode;                              // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    const unsigned char* szFileName;        // 0x30

    __forceinline bool HasClass() const { return nUnitType == 4 || nUnitType == 3; }
};
struct Node_140C26350
{
    int nHash;                              // 0x00
    int nKind;                              // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int nDirection;                         // 0x1C
    SharedPtr_140C26350 tCel;               // 0x20
    void* p30;                              // 0x30
    Node_140C26350* pPrevious;              // 0x38
    Node_140C26350* pNext;                  // 0x40
};
int sub_0000000140C26520(const CelContext_140C26350* pContext, int* pDirections, const void* pDraw);   // 0x0000000140C26520
unsigned int sub_0000000140B57440(const unsigned char* szText, int nFlags);   // 0x0000000140B57440
// iblis: differs this caller loads the whole register with the flags
extern Node_140C26350* g_0000000141E59BD0[0x2000];   // 0x0000000141E59BD0

__forceinline Node_140C26350* NewNode()
{
    sub_000000014075F1C0();
    Node_140C26350* const pNode = static_cast<Node_140C26350*>(allocator.vtable->Allocate(&allocator, sizeof(Node_140C26350), 0x10));
    memset(pNode, 0, sizeof(Node_140C26350));
    pNode->tCel.Init();
    return pNode;
}
__forceinline void Assign(SharedPtr_140C26350& rTo, const SharedPtr_140C26350& rFrom)
{
    RefCount_1400869B0* pRep = rFrom.pRep;
    void* pObject = rFrom.pObject;
    if (!pRep || pRep->IncrementIfNonZero())
        rTo.pObject = pObject;
    else
        rTo.pObject = nullptr;
    RefCount_1400869B0* pOld = rTo.pRep;
    rTo.pRep = pRep;
    if (pOld)
        pOld->DecrementUses();
}
__forceinline unsigned int GetHash(const CelContext_140C26350* pContext, const void* pDraw, int* pDirection, int* pDirections)
{
    const int nDirection = sub_0000000140C26520(pContext, pDirections, pDraw);
    *pDirection = nDirection;
    unsigned int nHash;
    if (pContext->nUnitType == 6 && pContext->nFlags & 2 || pContext->nUnitType == 3 || pContext->nUnitType == 4)
        nHash = sub_0000000140B57440(pContext->szFileName, 1) + nDirection;
    else
        nHash = pContext->nMode + pContext->n20 + pContext->n24 + pContext->n28 + pContext->n2C + nDirection;
    return (nHash ^ nHash >> 8 ^ nHash >> 16 ^ nHash >> 24) & 0x1FFF;
}

// The table is always the one global table; its parameter only stays in its home slot (non-original).
__forceinline void KeepHomeSlot(const void* const& pTable) {}

// Puts a cel into the table of drawn sprites, under the hash of what it is drawn with, and returns its node.
// 0x0000000140C26350
Node_140C26350* sub_0000000140C26350(void* pTable, const SharedPtr_140C26350* pCel, const CelContext_140C26350* pContext, const void* pDraw)
{
    KeepHomeSlot((char*)pTable);
    Node_140C26350* const pNode = NewNode();
    Assign(pNode->tCel, *pCel);
    int nDirections = 0;
    const unsigned int nHash = GetHash(pContext, pDraw, &pNode->nDirection, &nDirections);
    pNode->n08 = pContext->nMode;
    pNode->n0C = pContext->n20;
    pNode->n10 = pContext->n24;
    pNode->n14 = pContext->n28;
    pNode->n18 = pContext->n2C;
    if (pContext->nUnitType == 6 && pContext->nFlags & 2)
        pNode->nKind = pContext->nToken;
    else if (pContext->nUnitType == 4 || pContext->nUnitType == 3)
        pNode->nKind = pContext->nClass;
    pNode->pPrevious = nullptr;
    pNode->pNext = g_0000000141E59BD0[nHash];
    if (pNode->pNext)
        pNode->pNext->pPrevious = pNode;
    pNode->nHash = nHash;
    g_0000000141E59BD0[nHash] = pNode;
    return pNode;
}
