struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Listener_14146CF40
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Notify(void* pArg);        // 0x38
};

struct Entry_14146CF40
{
    Listener_14146CF40* pListener;          // 0x00
    void* pExtra;                           // 0x08
};

struct Registry_14146CF40
{
    char _unk0x00[0x90];
    Entry_14146CF40* pEntries;              // 0x90
    unsigned long long nCount;              // 0x98
    char _unk0xA0[0x8];
    _RTL_SRWLOCK tLock;                     // 0xA8
};

// Calls slot 7 of every registered listener with the argument, under the registry's lock.
// 0x000000014146CF40
void sub_000000014146CF40(Registry_14146CF40* pThis, void* pArg)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    for (Entry_14146CF40* pEntry = pThis->pEntries; pEntry != pThis->pEntries + pThis->nCount; ++pEntry)
        pEntry->pListener->Notify(pArg);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
