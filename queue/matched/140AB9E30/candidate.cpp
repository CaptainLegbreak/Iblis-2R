struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810
void sub_0000000140ABA020(void* pState, void* pResult);   // 0x0000000140ABA020

struct Lock_140AB9E30
{
    _RTL_SRWLOCK& tLock;

    Lock_140AB9E30(_RTL_SRWLOCK& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Lock_140AB9E30() { ReleaseSRWLockExclusive(&tLock); }
    void Unlock() { ReleaseSRWLockExclusive(&tLock); }
    void Relock() { AcquireSRWLockExclusive(&tLock); }
};

// A reference-counted async operation.
struct Op_140AB9E30
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Cancel();                  // 0x28

    long volatile nRefs;                    // 0x08
    char pad0C[0x32 - 0x0C];
    bool bCancelled;                        // 0x32
    char pad33[0x38 - 0x33];
    char tWaiters[1];                       // 0x38

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy();
    }
};

struct OpRef_140AB9E30
{
    Op_140AB9E30* pOp;

    OpRef_140AB9E30(Op_140AB9E30* p) : pOp(p)
    {
        if (pOp)
            pOp->AddRef();
    }
    ~OpRef_140AB9E30()
    {
        pOp->Release();
    }
};

struct Entry_140AB9E30
{
    void* pKey;
    Op_140AB9E30* pOp;
};

struct Span_140AB9E30
{
    Entry_140AB9E30* pData;
    unsigned int nCount;

    Entry_140AB9E30* begin() { return pData; }
    Entry_140AB9E30* end() { return pData + nCount; }
};

struct Tracker_140AB9E30
{
    void* p00;
    _RTL_SRWLOCK tLock;                     // 0x08
    char pad10[0x20 - 0x10];
    struct Entries
    {
        Entry_140AB9E30* pData;             // 0x20
        char pad08[0x1C - 0x08];
        unsigned int nCount;                // 0x3C

        Entry_140AB9E30* begin() { return pData; }
        Entry_140AB9E30* end() { return &pData[nCount]; }
    } tEntries;

    void CancelAll();
};

// Cancels every pending operation (clearing its waiter slot), then finishes them one by one with the lock let go
// around each, until none is left.
// 0x0000000140AB9E30
void Tracker_140AB9E30::CancelAll()
{
    Lock_140AB9E30 tGuard(tLock);
    if (tEntries.nCount != 0)
    {
        for (Entry_140AB9E30* pEntry = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; pEntry != pEnd; ++pEntry)
        {
            Op_140AB9E30* pOp = pEntry->pOp;
            void** pSlot = ((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pOp->tWaiters));
            OpRef_140AB9E30 tRef(pOp);
            pOp->bCancelled = true;
            pOp->Cancel();
            if (pSlot)
                *pSlot = nullptr;
        }
        while (tEntries.nCount != 0)
        {
            Entry_140AB9E30* pFirst = &tEntries.pData[0];
            tGuard.Unlock();
            sub_0000000140ABA020(this, pFirst->pKey);
            tGuard.Relock();
        }
    }
}
