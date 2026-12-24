struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IEntry_14146CFD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool IsReady();
};

struct Entry_14146CFD0
{
    IEntry_14146CFD0* pObject;          // 0x00
    void* pExtra;                       // 0x08
};

struct Owner_14146CFD0
{
    char pad00[0x90];
    Entry_14146CFD0* pEntries;          // 0x90
    unsigned long long nEntries;        // 0x98
    char padA0[0x08];
    _RTL_SRWLOCK lock;                  // 0xA8

    bool AreAllReady();

    // Returns false at the first entry that isn't ready.
    bool CheckEntries()
    {
        for (Entry_14146CFD0* pEntry = pEntries; pEntry != pEntries + nEntries; ++pEntry)
        {
            if (!pEntry->pObject->IsReady())
                return false;
        }
        return true;
    }
};

// Returns true when every entry reports ready, under the lock.
// 0x000000014146CFD0
bool Owner_14146CFD0::AreAllReady()
{
    AcquireSRWLockExclusive(&lock);
    bool bResult = CheckEntries();
    ReleaseSRWLockExclusive(&lock);
    return bResult;
}
