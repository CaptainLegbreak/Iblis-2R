struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Settings_140C84E20
{
    char pad0[0x38];
    int nState;
    char pad[0x40 - 0x38 - 4];
};

struct sub_0000000140C8BD00Vector
{
    Settings_140C84E20* pBegin;
    Settings_140C84E20* pEnd;
};

struct MessageVector_140C94B00
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C94B00
};

struct Object_140C8BD60
{
    void* pVTable;
    sub_0000000140C8BD00Vector entries;     // 0x08
    char pad18[0x68 - 0x18];
    long long nCurrent;                     // 0x68
    _RTL_SRWLOCK lock;                      // 0x70
    bool bStarted;                          // 0x78

    Settings_140C84E20* Current()
    {
        if (!entries.pEnd)
            ((MessageVector_140C94B00*)(&entries))->Resize(1);
        return &entries.pBegin[nCurrent];
    }
};

// Returns the current entry under the lock, marking it started (state 1) the first time.
// 0x0000000140C8BD60
Settings_140C84E20* sub_0000000140C8BD60(Object_140C8BD60* p)
{
    AcquireSRWLockExclusive(&p->lock);
    Settings_140C84E20* pEntry;
    if (!p->entries.pEnd)
        ((MessageVector_140C94B00*)(&p->entries))->Resize(1);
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
