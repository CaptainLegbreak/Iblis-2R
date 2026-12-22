extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* p);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nNew, long nOld);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

struct Global_1407C14D0;
Global_1407C14D0* sub_00000001407C14D0();   // 0x00000001407C14D0

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A shared object's counts, as std keeps them.
struct Counts_1407C9F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) - 1 == 0)
                DeleteThis();
        }
    }
    bool AddUse()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Reference_1407C9F90
{
    void* pObject;                          // 0x00
    Counts_1407C9F90* pCounts;              // 0x08

    Reference_1407C9F90(const Reference_1407C9F90& t)
    {
        Counts_1407C9F90* p = t.pCounts; pObject = t.pObject; pCounts = p;
        if (p && !p->AddUse())
            pObject = nullptr;
    }
    ~Reference_1407C9F90()
    {
        if (pCounts)
            pCounts->Release();
    }
};

struct Request_1407C9F90
{
    Reference_1407C9F90 tOwner;             // 0x00
    void* p10;                              // 0x10

    Request_1407C9F90(const Request_1407C9F90& t) : tOwner(t.tOwner), p10(t.p10) {}
};

struct SharedJob_1407C9F90
{
    virtual void Destroy(unsigned int nFlags);
    char aUnk08[0x20];
    volatile short nRefs;                   // 0x28
};

struct JobPtr_1407C9F90
{
    SharedJob_1407C9F90* pShared;           // 0x00

    ~JobPtr_1407C9F90()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            SharedJob_1407C9F90* pJob = pShared;
            pJob->Destroy(0);
            ((PoolAllocator*)((char*)sub_00000001407C14D0() + 0x1A8))->Free(pJob);
        }
    }
};

JobPtr_1407C9F90 sub_00000001407C4C80(Request_1407C9F90 tRequest);   // 0x00000001407C4C80
// iblis: differs what it returns and takes, as this caller builds and releases them

struct Entry_1407C9F90
{
    char aUnk00[0x58];
    int nState;                             // 0x58
};

struct Owner_1407C9F90
{
    char aUnk000[0x360];
    Entry_1407C9F90** ppEntries;            // 0x360
    unsigned long long nEntries;            // 0x368
    char aUnk370[0x37C - 0x370];
    unsigned char bStopped : 1;             // 0x37C
    char aUnk37D[0x391 - 0x37D];
    bool bPending;                          // 0x391

    void Resume(Request_1407C9F90 tRequest);
};

// Puts the entries that waited back to work, and starts the job for the request unless the owner is stopped.
// 0x00000001407C9F90
void Owner_1407C9F90::Resume(Request_1407C9F90 tRequest)
{
    Owner_1407C9F90* pOwner = this;
    Request_1407C9F90& tNow = tRequest;
    Entry_1407C9F90** ppEnd = pOwner->ppEntries + pOwner->nEntries;
    for (Entry_1407C9F90** pp = pOwner->ppEntries; pp != ppEnd; ++pp)
    {
        Entry_1407C9F90* pEntry = *pp;
        if (pEntry->nState == 4)
            pEntry->nState = pOwner->bStopped * 2 + 1;
        else if (pEntry->nState == 5)
            pEntry->nState = 2;
    }
    if (!pOwner->bStopped)
    {
        pOwner->bPending = true;
        sub_00000001407C4C80(tNow);
    }
}
