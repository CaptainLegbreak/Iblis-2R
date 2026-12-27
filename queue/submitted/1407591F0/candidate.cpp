extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* p);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nNew, long nOld);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

struct Global_140750C80;
Global_140750C80* sub_0000000140750C80();   // 0x0000000140750C80

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A shared object's counts, as std keeps them.
struct Counts_1407591F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1); const long nLeft = nOld - 1;
            if (nLeft == 0)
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

struct Reference_1407591F0
{
    void* pObject;                          // 0x00
    Counts_1407591F0* pCounts;              // 0x08

    Reference_1407591F0(const Reference_1407591F0& t)
    {
        Counts_1407591F0* p = t.pCounts; pObject = t.pObject; pCounts = p;
        if (p && !p->AddUse())
            pObject = nullptr;
    }
    ~Reference_1407591F0()
    {
        if (pCounts)
            pCounts->Release();
    }
};

struct Request_1407591F0
{
    Reference_1407591F0 tOwner;             // 0x00
    void* p10;                              // 0x10

    Request_1407591F0(const Request_1407591F0& t) : tOwner(t.tOwner), p10(t.p10) {}
};

struct SharedJob_1407591F0
{
    virtual void Destroy(unsigned int nFlags);
    char aUnk08[0x20];
    short nRefs;                   // 0x28
};

struct JobPtr_1407591F0
{
    SharedJob_1407591F0* pShared;           // 0x00

    ~JobPtr_1407591F0()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            SharedJob_1407591F0* pJob = pShared;
            pJob->Destroy(0);
            ((PoolAllocator*)((char*)sub_0000000140750C80() + 0x1A8))->Free(pJob);
        }
    }
};

JobPtr_1407591F0 sub_00000001407544D0(Request_1407591F0 tRequest);   // 0x00000001407544D0
// iblis: differs what it returns and takes, as this caller builds and releases them

struct Entry_1407591F0
{
    char aUnk00[0x58];
    int nState;                             // 0x58
};

struct Entry_1407591F0;
struct List_ppEntries
{
    Entry_1407591F0** pData;
    unsigned long long nSize;
    __forceinline Entry_1407591F0** begin() const { return pData; }
    __forceinline Entry_1407591F0** end() const { return pData + nSize; }
};
struct Owner_1407591F0
{
    char aUnk000[0x360];
    List_ppEntries vppEntries;
    char aUnk370[0x37C - 0x370];
    unsigned char bStopped : 1;             // 0x37C
    char aUnk37D[0x391 - 0x37D];
    bool bPending;                          // 0x391

    void Resume(Request_1407591F0 tRequest);
};

// Puts the entries that waited back to work, and starts the job for the request unless the owner is stopped.
// 0x00000001407591F0
void Owner_1407591F0::Resume(Request_1407591F0 tRequest)
{
    Owner_1407591F0* pOwner = this;
    Request_1407591F0& tNow = tRequest;
    Entry_1407591F0** ppEnd = pOwner->vppEntries.end();
    for (Entry_1407591F0** pp = pOwner->vppEntries.pData; pp != ppEnd; ++pp)
    {
        Entry_1407591F0* pEntry = *pp;
        if (pEntry->nState == 4)
            pEntry->nState = pOwner->bStopped * 2 + 1;
        else if (pEntry->nState == 5)
            pEntry->nState = 2;
    }
    if (!pOwner->bStopped)
    {
        pOwner->bPending = true;
        sub_00000001407544D0(tNow);
    }
}
