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

struct sub_0000000140C8C110Strc
{
    void* pVTable;
    sub_0000000140C8C110Vector entries;
    char pad18[0x60 - 0x18];
    long long nIndex;
    char pad[0x70 - 0x60 - 8];
    _RTL_SRWLOCK lock;
};

// 0x0000000140C8C110
bool sub_0000000140C8C110(sub_0000000140C8C110Strc* p)
{
    AcquireSRWLockExclusive(&p->lock);
    if (!p->entries.pEnd)
        ((MessageVector_140657440*)(&p->entries))->Resize(1);
    bool bResult = p->entries.pBegin[p->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&p->lock);
    return bResult;
}
