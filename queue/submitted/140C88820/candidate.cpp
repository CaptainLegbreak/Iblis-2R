struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_0000000140C88820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();

    unsigned char aData[0x28];              // 0x08
    int nState;                             // 0x30
};

struct Pending_0000000140C88820
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    _RTL_SRWLOCK tLock;                     // 0x10
    bool bSet;                              // 0x18

    void Clear()
    {
        pFirst = nullptr;
        pSecond = nullptr;
        bSet = false;
    }
};

struct Object_0000000140C88820
{
    void* pVtbl;                            // 0x000
    Entry_0000000140C88820* pEntries;       // 0x008
    unsigned long long nEntries;            // 0x010
    unsigned char pad018[0x1E0 - 0x18];
    Pending_0000000140C88820 tPending;      // 0x1E0
};

// Under the lock: clears the pending state, then clears and resets every entry.
// 0x0000000140C88820
void sub_0000000140C88820(Object_0000000140C88820* pObject)
{
    AcquireSRWLockExclusive(&pObject->tPending.tLock);
    pObject->tPending.Clear();
    for (Entry_0000000140C88820* pEntry = pObject->pEntries, *pEnd = pObject->pEntries + pObject->nEntries; pEntry != pEnd; ++pEntry)
    {
        pEntry->nState = 0;
        pEntry->Reset();
    }
    ReleaseSRWLockExclusive(&pObject->tPending.tLock);
}
