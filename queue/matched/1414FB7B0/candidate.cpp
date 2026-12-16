struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Listener_1414FB7B0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Notify(float fValue);      // 0x20
};

struct Entry_1414FB7B0
{
    Listener_1414FB7B0* pListener;          // 0x00
    void* pExtra;                           // 0x08
};

struct Registry_1414FB7B0
{
    char _unk0x00[0x90];
    Entry_1414FB7B0* pEntries;              // 0x90
    unsigned long long nCount;              // 0x98
    char _unk0xA0[0x8];
    _RTL_SRWLOCK tLock;                     // 0xA8
};

// Calls slot 4 of every registered listener with the value, under the registry's lock.
// 0x00000001414FB7B0
void sub_00000001414FB7B0(Registry_1414FB7B0* pThis, float fValue)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    for (Entry_1414FB7B0* pEntry = pThis->pEntries; pEntry != pThis->pEntries + pThis->nCount; ++pEntry)
        pEntry->pListener->Notify(fValue);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
