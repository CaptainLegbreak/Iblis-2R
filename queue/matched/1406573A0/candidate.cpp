struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C8C110Entry
{
    char pad0[0x38];
    int nState;
    char pad[0x40 - 0x38 - 4];
};

struct sub_0000000140C8C110Vector
{
    sub_0000000140C8C110Entry* pBegin;
    sub_0000000140C8C110Entry* pEnd;
};

struct MessageVector_140657440
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140657440
};

struct Pool_1406573A0
{
    void* pVTable;
    sub_0000000140C8C110Vector entries;                          // 0x08
    char pad18[0x68 - 0x18];
    long long nIndex;                       // 0x68
    _RTL_SRWLOCK lock;                      // 0x70
    bool bStarted;                          // 0x78

    sub_0000000140C8C110Entry* Current()
    {
        if (!entries.pEnd)
            ((MessageVector_140657440*)(&entries))->Resize(1);
        return &entries.pBegin[nIndex];
    }
};

// Returns the current entry under the lock; the first time, it also marks the entry as started (state 1).
// 0x00000001406573A0
sub_0000000140C8C110Entry* sub_00000001406573A0(Pool_1406573A0* p)
{
    AcquireSRWLockExclusive(&p->lock);
    sub_0000000140C8C110Entry* pEntry;
    p->Current();
    if (p->bStarted)
    {
        pEntry = &p->entries.pBegin[p->nIndex];
    }
    else
    {
        pEntry = p->Current();
        p->bStarted = true;
        pEntry->nState = 1;
    }
    ReleaseSRWLockExclusive(&p->lock);
    return pEntry;
}
