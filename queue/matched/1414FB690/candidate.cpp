struct SRWLOCK_1414FB690 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_1414FB690* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_1414FB690* pLock);

struct Listener_1414FB690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify();
};

struct Entry_1414FB690
{
    Listener_1414FB690* pListener;
    void* p08;
};

struct Owner_1414FB690
{
    char pad00[0x90];
    Entry_1414FB690* pEntries;      // 0x90
    unsigned long long nEntries;    // 0x98
    char padA0[8];
    SRWLOCK_1414FB690 tLock;        // 0xA8
};

// Notifies every registered listener under the exclusive lock.
// 0x00000001414FB690
void sub_00000001414FB690(Owner_1414FB690* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    for (Entry_1414FB690* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
        pEntry->pListener->Notify();
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
