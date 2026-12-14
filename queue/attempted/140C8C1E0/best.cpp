// 0x140C8C1E0: under the exclusive lock at +0x78, clear the pending state and
// reset every 0x48-byte entry (zero its counter, then call its vslot 3).

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C8C1E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    char pad08[0x38];
    int nCounter;   // +0x40
    int pad44;
};

struct Owner_140C8C1E0
{
    void* pVtbl;               // +0x00
    Entry_140C8C1E0* pEntries; // +0x08
    unsigned long long nCount; // +0x10
    char pad18[0x50];
    void* p68;                 // +0x68
    void* p70;                 // +0x70
    _RTL_SRWLOCK lock;         // +0x78
    bool b80;                  // +0x80
};

// 0x0000000140C8C1E0
void sub_140C8C1E0(Owner_140C8C1E0* pThis)
{
    AcquireSRWLockExclusive(&pThis->lock);
    pThis->p68 = nullptr;
    pThis->p70 = nullptr;
    pThis->b80 = false;
    Entry_140C8C1E0* pEnd = pThis->pEntries + pThis->nCount;
    for (Entry_140C8C1E0* p = pThis->pEntries; p != pEnd; ++p)
    {
        p->nCounter = 0;
        p->Reset();
    }
    ReleaseSRWLockExclusive(&pThis->lock);
}
