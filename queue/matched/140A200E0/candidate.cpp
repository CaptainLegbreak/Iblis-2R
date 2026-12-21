// 0x0000000140A200E0  under the lock, retires finished batches from the front of the pending list: a batch whose every
// fence has been reached is unlinked and freed; the first batch still waiting on a fence is returned (null when none).

struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Lock_140A1F350
{
    _RTL_CRITICAL_SECTION* pSection;
    Lock_140A1F350(_RTL_CRITICAL_SECTION* p) : pSection(p) { if (pSection) EnterCriticalSection(pSection); }
    ~Lock_140A1F350() { if (pSection) LeaveCriticalSection(pSection); }
};

struct Link_140A1F350
{
    Link_140A1F350* pNext;          // 0x00
    Link_140A1F350* pPrev;          // 0x08
};

struct FenceSource_140A200E0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual unsigned long long GetCompletedValue();
};

struct Fence_140A200E0
{
    FenceSource_140A200E0** ppSource;       // 0x00
    unsigned long long nValue;              // 0x08
};

struct Batch_140A200E0
{
    void* pUnknown00;                       // 0x00
    unsigned int nFences;                   // 0x08
    Link_140A1F350 tLink;                   // 0x10
    Fence_140A200E0 aFences[1];             // 0x20
};

struct Allocator_140A200E0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_140A200E0
{
    char aUnknown00[0x20];
    _RTL_CRITICAL_SECTION tLock;            // 0x20
    char aUnknown48[0x98 - 0x48];
    Link_140A1F350 tPending;                // 0x98
    char aUnknownA8[0xC0 - 0xA8];
    Allocator_140A200E0* pAllocator;        // 0xC0

    Batch_140A200E0* RetireFinished();
};

// 0x0000000140A200E0
Batch_140A200E0* Queue_140A200E0::RetireFinished()
{
    Lock_140A1F350 tGuard(&tLock);
    while (tPending.pNext != &tPending)
    {
        Batch_140A200E0* pBatch = (Batch_140A200E0*)((char*)tPending.pNext - 0x10);
        for (unsigned int i = 0; i < pBatch->nFences; ++i)
        {
            Fence_140A200E0& tFence = pBatch->aFences[i];
            if (tFence.nValue > (*tFence.ppSource)->GetCompletedValue())
                return pBatch;
        }
        Link_140A1F350* pLink = tPending.pNext;
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
        pAllocator->Free(pBatch);
    }
    return nullptr;
}
