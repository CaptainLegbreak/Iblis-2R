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

struct Interface_141D0B640;
struct Interface_141D0B640_VTable
{
    void* unk0x000[0x30 / 8];
    void (*Slot030)(Interface_141D0B640* pThis, void* pResource);   // 0x30
};

struct Interface_141D0B640
{
    Interface_141D0B640_VTable* vtbl;       // 0x00
    char pad0x08[0x08];
    IAllocator* pAllocator;                 // 0x10
};

extern Interface_141D0B640* g_0000000141D0B640;     // 0x0000000141D0B640

struct Releasable_140900BC0
{
    virtual void Destroy(bool bFree);
    virtual void Release();
};

struct Node_140900BC0
{
    Node_140900BC0* pNext;                  // 0x00
    Node_140900BC0* pPrev;                  // 0x08
    void* pResource;                        // 0x10
    Releasable_140900BC0 tReleasable;       // 0x18
    char pad0x20[0x08];
    bool bConstructed;                      // 0x28
};

struct ListHead_140900BC0
{
    Node_140900BC0* pNext;                  // 0x00
    Node_140900BC0* pPrev;                  // 0x08
};

struct PendingList_140900BC0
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

struct Pool_140900BC0
{
    void* pContext;                         // 0x00
    ListHead_140900BC0 aBuckets[3];         // 0x08
    unsigned int nFrame;                    // 0x38
    unsigned int nBuckets;                  // 0x3C
    SRWLOCK tLock;                          // 0x40
};

void sub_0000000140A15EF0(Pool_140900BC0* pPool, void* pItem);   // 0x0000000140A15EF0
void sub_0000000140A15F00(Pool_140900BC0* pPool, void* pItem);   // 0x0000000140A15F00
void sub_0000000140A15FD0(Pool_140900BC0* pPool, ListHead_140900BC0* pHead);   // 0x0000000140A15FD0

struct ReleaseQueue_140900BC0
{
    SRWLOCK tPendingLock;                   // 0x0000
    PendingList_140900BC0 tPendingA;        // 0x0008
    PendingList_140900BC0 tPendingB;        // 0x0820
    SRWLOCK tBucketLock;                    // 0x1038
    ListHead_140900BC0 aBuckets[3];         // 0x1040
    Pool_140900BC0 tPool;                   // 0x1070
    unsigned int nFrame;                    // 0x10B8
    unsigned int nBuckets;                  // 0x10BC
};

// 0x0000000140900BC0
void sub_0000000140900BC0(ReleaseQueue_140900BC0* pThis)
{
    unsigned long long nCount = 0;

    AcquireSRWLockExclusive(&pThis->tPendingLock);
    void** pItem = pThis->tPendingA.pData;
    while (nCount < 32 && pItem != pThis->tPendingA.pData + pThis->tPendingA.nSize)
    {
        sub_0000000140A15F00(&pThis->tPool, *pItem);
        ++nCount;
        ++pItem;
    }
    pThis->tPendingA.Erase(pThis->tPendingA.pData, pItem);

    pItem = pThis->tPendingB.pData;
    while (nCount < 32 && pItem != pThis->tPendingB.pData + pThis->tPendingB.nSize)
    {
        sub_0000000140A15EF0(&pThis->tPool, *pItem);
        ++nCount;
        ++pItem;
    }
    pThis->tPendingB.Erase(pThis->tPendingB.pData, pItem);
    ReleaseSRWLockExclusive(&pThis->tPendingLock);

    AcquireSRWLockExclusive(&pThis->tBucketLock);
    pThis->nFrame = (pThis->nFrame + 1) % pThis->nBuckets;
    ListHead_140900BC0* pHead = &pThis->aBuckets[pThis->nFrame];
    Node_140900BC0* pNode = pHead->pNext;
    Node_140900BC0* pNext = pNode->pNext;
    while (nCount < 32 && pNode != (Node_140900BC0*)pHead)
    {
        g_0000000141D0B640->vtbl->Slot030(g_0000000141D0B640, pNode->pResource);
        pNode->tReleasable.Release();
        ++nCount;
        IAllocator* pAllocator = g_0000000141D0B640->pAllocator;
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
    if (pHead->pNext != (Node_140900BC0*)pHead)
    {
        ListHead_140900BC0* pTarget = &pThis->aBuckets[(pThis->nFrame + 1) % pThis->nBuckets];
        Node_140900BC0* pFirst = pHead->pNext;
        Node_140900BC0* pLast = pFirst->pPrev;
        pLast->pNext = (Node_140900BC0*)pHead;
        pHead->pPrev->pNext = (Node_140900BC0*)pTarget;
        pTarget->pPrev->pNext = pFirst;
        Node_140900BC0* pOldPrev = pTarget->pPrev;
        pTarget->pPrev = pHead->pPrev;
        pHead->pPrev = pFirst->pPrev;
        pFirst->pPrev = pOldPrev;
    }
    ReleaseSRWLockExclusive(&pThis->tBucketLock);

    Pool_140900BC0* pPool = &pThis->tPool;
    AcquireSRWLockExclusive(&pPool->tLock);
    pPool->nFrame = (pPool->nFrame + 1) % pPool->nBuckets;
    sub_0000000140A15FD0(pPool, &pPool->aBuckets[pPool->nFrame]);
    ReleaseSRWLockExclusive(&pPool->tLock);
}
