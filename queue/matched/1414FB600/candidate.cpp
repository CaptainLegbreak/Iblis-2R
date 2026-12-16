struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IEntry_1414FB600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool IsReady();
};

struct Entry_1414FB600
{
    IEntry_1414FB600* pObject;          // 0x00
    void* pExtra;                       // 0x08
};

struct Owner_1414FB600
{
    char pad00[0x90];
    Entry_1414FB600* pEntries;          // 0x90
    unsigned long long nEntries;        // 0x98
    char padA0[0x08];
    _RTL_SRWLOCK lock;                  // 0xA8

    bool AreAllReady();

    // Returns false at the first entry that isn't ready.
    bool CheckEntries()
    {
        for (Entry_1414FB600* pEntry = pEntries; pEntry != pEntries + nEntries; ++pEntry)
        {
            if (!pEntry->pObject->IsReady())
                return false;
        }
        return true;
    }
};

// Returns true when every entry reports ready, under the lock.
// 0x00000001414FB600
bool Owner_1414FB600::AreAllReady()
{
    AcquireSRWLockExclusive(&lock);
    bool bResult = CheckEntries();
    ReleaseSRWLockExclusive(&lock);
    return bResult;
}
