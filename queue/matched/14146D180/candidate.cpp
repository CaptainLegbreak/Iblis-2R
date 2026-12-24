struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Listener_14146D180
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Notify(float fValue);      // 0x20
};

struct Entry_14146D180
{
    Listener_14146D180* pListener;          // 0x00
    void* pExtra;                           // 0x08
};

struct Registry_14146D180
{
    char _unk0x00[0x90];
    Entry_14146D180* pEntries;              // 0x90
    unsigned long long nCount;              // 0x98
    char _unk0xA0[0x8];
    _RTL_SRWLOCK tLock;                     // 0xA8
};

// Calls slot 4 of every registered listener with the value, under the registry's lock.
// 0x000000014146D180
void sub_000000014146D180(Registry_14146D180* pThis, float fValue)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    for (Entry_14146D180* pEntry = pThis->pEntries; pEntry != pThis->pEntries + pThis->nCount; ++pEntry)
        pEntry->pListener->Notify(fValue);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
