// 0x00000001409AD4D0  under the lock, retires finished batches from the front of the pending list: a batch whose every
// fence has been reached is unlinked and freed; the first batch still waiting on a fence is returned (null when none).

struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Lock_1409AC740
{
    _RTL_CRITICAL_SECTION* pSection;
    Lock_1409AC740(_RTL_CRITICAL_SECTION* p) : pSection(p) { if (pSection) EnterCriticalSection(pSection); }
    ~Lock_1409AC740() { if (pSection) LeaveCriticalSection(pSection); }
};

struct Link_1409AC740
{
    Link_1409AC740* pNext;          // 0x00
    Link_1409AC740* pPrev;          // 0x08
};

struct FenceSource_1409AD4D0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual unsigned long long GetCompletedValue();
};

struct Fence_1409AD4D0
{
    FenceSource_1409AD4D0** ppSource;       // 0x00
    unsigned long long nValue;              // 0x08
};

struct Batch_1409AD4D0
{
    void* pUnknown00;                       // 0x00
    unsigned int nFences;                   // 0x08
    Link_1409AC740 tLink;                   // 0x10
    Fence_1409AD4D0 aFences[1];             // 0x20
};

struct Allocator_1409AD4D0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_1409AD4D0
{
    char aUnknown00[0x20];
    _RTL_CRITICAL_SECTION tLock;            // 0x20
    char aUnknown48[0x98 - 0x48];
    Link_1409AC740 tPending;                // 0x98
    char aUnknownA8[0xC0 - 0xA8];
    Allocator_1409AD4D0* pAllocator;        // 0xC0

    Batch_1409AD4D0* RetireFinished();
};

// 0x00000001409AD4D0
Batch_1409AD4D0* Queue_1409AD4D0::RetireFinished()
{
    Lock_1409AC740 tGuard(&tLock);
    while (tPending.pNext != &tPending)
    {
        Batch_1409AD4D0* pBatch = (Batch_1409AD4D0*)((char*)tPending.pNext - 0x10);
        for (unsigned int i = 0; i < pBatch->nFences; ++i)
        {
            Fence_1409AD4D0& tFence = pBatch->aFences[i];
            if (tFence.nValue > (*tFence.ppSource)->GetCompletedValue())
                return pBatch;
        }
        Link_1409AC740* pLink = tPending.pNext;
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
        pAllocator->Free(pBatch);
    }
    return nullptr;
}
