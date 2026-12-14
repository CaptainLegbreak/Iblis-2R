struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Listener_1414FB720
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Notify(void* pArg);        // 0x28
};

struct Entry_1414FB720
{
    Listener_1414FB720* pListener;          // 0x00
    void* pExtra;                           // 0x08
};

struct Registry_1414FB720
{
    char _unk0x00[0x90];
    Entry_1414FB720* pEntries;              // 0x90
    unsigned long long nCount;              // 0x98
    char _unk0xA0[0x8];
    _RTL_SRWLOCK tLock;                     // 0xA8
};

// Calls slot 5 of every registered listener with the argument, under the registry's lock.
// 0x00000001414FB720
void sub_00000001414FB720(Registry_1414FB720* pThis, void* pArg)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    for (Entry_1414FB720* pEntry = pThis->pEntries; pEntry != pThis->pEntries + pThis->nCount; ++pEntry)
        pEntry->pListener->Notify(pArg);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
