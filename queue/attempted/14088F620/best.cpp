// Per-frame flush of a deferred release queue: hands up to 32 pending items from each of two
// lists to the bucket allocator, releases up to 32 nodes of the next frame bucket, splices what is
// left into the following bucket, then frees the allocator's oldest frame bucket.
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memmove)

typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Interface_141C1C470;
struct Interface_141C1C470_VTable
{
    void* unk0x000[0x30 / 8];
    void (*Slot030)(Interface_141C1C470* pThis, void* pResource);   // 0x30
};

struct Interface_141C1C470
{
    Interface_141C1C470_VTable* vtbl;       // 0x00
    char pad0x08[0x08];
    IAllocator* pAllocator;                 // 0x10
};

extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470

struct Releasable_14088F620
{
    virtual void Destroy(bool bFree);
    virtual void Release();
};

struct Node_14088F620
{
    Node_14088F620* pNext;                  // 0x00
    Node_14088F620* pPrev;                  // 0x08
    void* pResource;                        // 0x10
    Releasable_14088F620 tReleasable;       // 0x18
    char pad0x20[0x08];
    bool bConstructed;                      // 0x28
};

struct ListHead_14088F620
{
    Node_14088F620* pNext;                  // 0x00
    Node_14088F620* pPrev;                  // 0x08
};

struct PendingList_14088F620
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    void* aInline[0x100];                   // 0x18

    void Erase(void** pFirst, void** pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMove = pData + nSize - pLast;
            memmove(pFirst, pLast, nMove * 8);
            nSize = pFirst + nMove - pData;
        }
    }
};

struct Pool_14088F620
{
    void* pContext;                         // 0x00
    ListHead_14088F620 aBuckets[3];         // 0x08
    unsigned int nFrame;                    // 0x38
    unsigned int nBuckets;                  // 0x3C
    SRWLOCK tLock;                          // 0x40
};

void sub_00000001409A32E0(Pool_14088F620* pPool, void* pItem);   // 0x00000001409A32E0
void sub_00000001409A32F0(Pool_14088F620* pPool, void* pItem);   // 0x00000001409A32F0
void sub_00000001409A33C0(Pool_14088F620* pPool, ListHead_14088F620* pHead);   // 0x00000001409A33C0

struct ReleaseQueue_14088F620
{
    SRWLOCK tPendingLock;                   // 0x0000
    PendingList_14088F620 tPendingA;        // 0x0008
    PendingList_14088F620 tPendingB;        // 0x0820
    SRWLOCK tBucketLock;                    // 0x1038
    ListHead_14088F620 aBuckets[3];         // 0x1040
    Pool_14088F620 tPool;                   // 0x1070
    unsigned int nFrame;                    // 0x10B8
    unsigned int nBuckets;                  // 0x10BC
};

// 0x000000014088F620
void sub_000000014088F620(ReleaseQueue_14088F620* pThis)
{
    unsigned long long nCount = 0;

    AcquireSRWLockExclusive(&pThis->tPendingLock);
    void** pItem = pThis->tPendingA.pData;
    while (nCount < 32 && pItem != pThis->tPendingA.pData + pThis->tPendingA.nSize)
    {
        sub_00000001409A32F0(&pThis->tPool, *pItem);
        ++nCount;
        ++pItem;
    }
    pThis->tPendingA.Erase(pThis->tPendingA.pData, pItem);

    pItem = pThis->tPendingB.pData;
    while (nCount < 32 && pItem != pThis->tPendingB.pData + pThis->tPendingB.nSize)
    {
        sub_00000001409A32E0(&pThis->tPool, *pItem);
        ++nCount;
        ++pItem;
    }
    pThis->tPendingB.Erase(pThis->tPendingB.pData, pItem);
    ReleaseSRWLockExclusive(&pThis->tPendingLock);

    AcquireSRWLockExclusive(&pThis->tBucketLock);
    pThis->nFrame = (pThis->nFrame + 1) % pThis->nBuckets;
    ListHead_14088F620* pHead = &pThis->aBuckets[pThis->nFrame];
    Node_14088F620* pNode = pHead->pNext;
    Node_14088F620* pNext = pNode->pNext;
    while (nCount < 32 && pNode != (Node_14088F620*)pHead)
    {
        g_0000000141C1C470->vtbl->Slot030(g_0000000141C1C470, pNode->pResource);
        pNode->tReleasable.Release();
        ++nCount;
        IAllocator* pAllocator = g_0000000141C1C470->pAllocator;
        if (pNode->bConstructed)
        {
            pNode->tReleasable.Destroy(false);
            pNode->bConstructed = false;
        }
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
        pNode->pPrev = pNode;
        pNode->pNext = pNode;
        pAllocator->Free(pNode);
        pNode = pNext;
        pNext = pNext->pNext;
    }
    if (pHead->pNext != (Node_14088F620*)pHead)
    {
        ListHead_14088F620* pTarget = &pThis->aBuckets[(pThis->nFrame + 1) % pThis->nBuckets];
        Node_14088F620* pFirst = pHead->pNext;
        Node_14088F620* pLast = pFirst->pPrev;
        pLast->pNext = (Node_14088F620*)pHead;
        pHead->pPrev->pNext = (Node_14088F620*)pTarget;
        pTarget->pPrev->pNext = pFirst;
        Node_14088F620* pOldPrev = pTarget->pPrev;
        pTarget->pPrev = pHead->pPrev;
        pHead->pPrev = pFirst->pPrev;
        pFirst->pPrev = pOldPrev;
    }
    ReleaseSRWLockExclusive(&pThis->tBucketLock);

    Pool_14088F620* pPool = &pThis->tPool;
    AcquireSRWLockExclusive(&pPool->tLock);
    pPool->nFrame = (pPool->nFrame + 1) % pPool->nBuckets;
    sub_00000001409A33C0(pPool, &pPool->aBuckets[pPool->nFrame]);
    ReleaseSRWLockExclusive(&pPool->tLock);
}
