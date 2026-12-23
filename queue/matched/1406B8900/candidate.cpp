struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C867C0Entry
{
    char pad0[0x38];
    int nState;
    char pad[0x40 - 0x38 - 4];
};

struct sub_0000000140C867C0Vector
{
    sub_0000000140C867C0Entry* pBegin;
    sub_0000000140C867C0Entry* pEnd;
};

struct MessageVector_1406B89A0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001406B89A0
};

struct Pool_1406B8900
{
    void* pVTable;
    sub_0000000140C867C0Vector entries;                          // 0x08
    char pad18[0x68 - 0x18];
    long long nIndex;                       // 0x68
    _RTL_SRWLOCK lock;                      // 0x70
    bool bStarted;                          // 0x78

    sub_0000000140C867C0Entry* Current()
    {
        if (!entries.pEnd)
            ((MessageVector_1406B89A0*)(&entries))->Resize(1);
        return &entries.pBegin[nIndex];
    }
};

// Returns the current entry under the lock; the first time, it also marks the entry as started (state 1).
// 0x00000001406B8900
sub_0000000140C867C0Entry* sub_00000001406B8900(Pool_1406B8900* p)
{
    AcquireSRWLockExclusive(&p->lock);
    sub_0000000140C867C0Entry* pEntry;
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
