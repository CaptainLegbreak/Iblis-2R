struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Listener_14146D0F0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Notify(void* pArg);        // 0x28
};

struct Entry_14146D0F0
{
    Listener_14146D0F0* pListener;          // 0x00
    void* pExtra;                           // 0x08
};

struct Registry_14146D0F0
{
    char _unk0x00[0x90];
    Entry_14146D0F0* pEntries;              // 0x90
    unsigned long long nCount;              // 0x98
    char _unk0xA0[0x8];
    _RTL_SRWLOCK tLock;                     // 0xA8
};

// Calls slot 5 of every registered listener with the argument, under the registry's lock.
// 0x000000014146D0F0
void sub_000000014146D0F0(Registry_14146D0F0* pThis, void* pArg)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    for (Entry_14146D0F0* pEntry = pThis->pEntries; pEntry != pThis->pEntries + pThis->nCount; ++pEntry)
        pEntry->pListener->Notify(pArg);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
