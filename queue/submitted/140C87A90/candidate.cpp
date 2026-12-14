// Under the lock, clears the two pointers and the flag, then resets every entry (zeroing its counter at +0x38 and
// calling its virtual reset).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_0000000140C87A90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();                   // +0x18
    char a08[0x30];
    int n38;                                // 0x38
    char a3C[0x04];
};

struct Owner_0000000140C87A90
{
    char a00[0x08];
    Entry_0000000140C87A90* pEntries;       // 0x08
    unsigned long long nEntries;            // 0x10
    char a18[0x220 - 0x18];
    void* p2A0;                             // 0x220
    void* p2A8;                             // 0x228
    _RTL_SRWLOCK tLock;                     // 0x230
    bool b2B8;                              // 0x238
};

// 0x0000000140C87A90
void sub_0000000140C87A90(Owner_0000000140C87A90* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->p2A0 = 0;
    pThis->p2A8 = 0;
    pThis->b2B8 = false;
    _ReadWriteBarrier();
    Entry_0000000140C87A90* pEnd = pThis->pEntries + pThis->nEntries;
    for (Entry_0000000140C87A90* p = pThis->pEntries; p != pEnd; ++p)
    {
        p->n38 = 0;
        p->Reset();
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
}
