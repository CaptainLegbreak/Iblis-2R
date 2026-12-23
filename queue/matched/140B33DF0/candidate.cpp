struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0
void sub_0000000140B33FE0(void* pState, void* pResult);   // 0x0000000140B33FE0

struct Lock_140B33DF0
{
    _RTL_SRWLOCK& tLock;

    Lock_140B33DF0(_RTL_SRWLOCK& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Lock_140B33DF0() { ReleaseSRWLockExclusive(&tLock); }
    void Unlock() { ReleaseSRWLockExclusive(&tLock); }
    void Relock() { AcquireSRWLockExclusive(&tLock); }
};

// A reference-counted async operation.
struct Op_140B33DF0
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

struct OpRef_140B33DF0
{
    Op_140B33DF0* pOp;

    OpRef_140B33DF0(Op_140B33DF0* p) : pOp(p)
    {
        if (pOp)
            pOp->AddRef();
    }
    ~OpRef_140B33DF0()
    {
        pOp->Release();
    }
};

struct Entry_140B33DF0
{
    void* pKey;
    Op_140B33DF0* pOp;
};

struct Span_140B33DF0
{
    Entry_140B33DF0* pData;
    unsigned int nCount;

    Entry_140B33DF0* begin() { return pData; }
    Entry_140B33DF0* end() { return pData + nCount; }
};

struct Tracker_140B33DF0
{
    void* p00;
    _RTL_SRWLOCK tLock;                     // 0x08
    char pad10[0x20 - 0x10];
    struct Entries
    {
        Entry_140B33DF0* pData;             // 0x20
        char pad08[0x1C - 0x08];
        unsigned int nCount;                // 0x3C

        Entry_140B33DF0* begin() { return pData; }
        Entry_140B33DF0* end() { return &pData[nCount]; }
    } tEntries;

    void CancelAll();
};

// Cancels every pending operation (clearing its waiter slot), then finishes them one by one with the lock let go
// around each, until none is left.
// 0x0000000140B33DF0
void Tracker_140B33DF0::CancelAll()
{
    Lock_140B33DF0 tGuard(tLock);
    if (tEntries.nCount != 0)
    {
        for (Entry_140B33DF0* pEntry = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; pEntry != pEnd; ++pEntry)
        {
            Op_140B33DF0* pOp = pEntry->pOp;
            void** pSlot = ((void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pOp->tWaiters));
            OpRef_140B33DF0 tRef(pOp);
            pOp->bCancelled = true;
            pOp->Cancel();
            if (pSlot)
                *pSlot = nullptr;
        }
        while (tEntries.nCount != 0)
        {
            Entry_140B33DF0* pFirst = &tEntries.pData[0];
            tGuard.Unlock();
            sub_0000000140B33FE0(this, pFirst->pKey);
            tGuard.Relock();
        }
    }
}
