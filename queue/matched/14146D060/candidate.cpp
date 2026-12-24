struct SRWLOCK_14146D060 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_14146D060* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_14146D060* pLock);

struct Listener_14146D060
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify();
};

struct Entry_14146D060
{
    Listener_14146D060* pListener;
    void* p08;
};

struct Owner_14146D060
{
    char pad00[0x90];
    Entry_14146D060* pEntries;      // 0x90
    unsigned long long nEntries;    // 0x98
    char padA0[8];
    SRWLOCK_14146D060 tLock;        // 0xA8
};

// Notifies every registered listener under the exclusive lock.
// 0x000000014146D060
void sub_000000014146D060(Owner_14146D060* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    for (Entry_14146D060* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
        pEntry->pListener->Notify();
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
