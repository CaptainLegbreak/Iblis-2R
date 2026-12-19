struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C8BD00Entry
{
    char pad0[0x38];
    int nState;
    char pad[0x40 - 0x38 - 4];
};

struct sub_0000000140C8BD00Vector
{
    sub_0000000140C8BD00Entry* pBegin;
    sub_0000000140C8BD00Entry* pEnd;
};

void sub_0000000140C94B00(sub_0000000140C8BD00Vector* pVector, int nCount);   // 0x0000000140C94B00

struct Object_140C8BD60
{
    void* pVTable;
    sub_0000000140C8BD00Vector entries;     // 0x08
    char pad18[0x68 - 0x18];
    long long nCurrent;                     // 0x68
    _RTL_SRWLOCK lock;                      // 0x70
    bool bStarted;                          // 0x78

    sub_0000000140C8BD00Entry* Current()
    {
        if (!entries.pEnd)
            sub_0000000140C94B00(&entries, 1);
        return &entries.pBegin[nCurrent];
    }
};

// Returns the current entry under the lock, marking it started (state 1) the first time.
// 0x0000000140C8BD60
sub_0000000140C8BD00Entry* sub_0000000140C8BD60(Object_140C8BD60* p)
{
    AcquireSRWLockExclusive(&p->lock);
    sub_0000000140C8BD00Entry* pEntry;
    if (!p->entries.pEnd)
        sub_0000000140C94B00(&p->entries, 1);
    if (p->bStarted)
    {
        pEntry = &p->entries.pBegin[p->nCurrent];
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
