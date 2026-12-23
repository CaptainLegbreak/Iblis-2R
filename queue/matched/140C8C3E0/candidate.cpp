struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C8C3E0Entry
{
    char pad0[0x40];
    int nState;
    char pad[0x48 - 0x40 - 4];
};

struct sub_0000000140C8C3E0Vector
{
    sub_0000000140C8C3E0Entry* pBegin;
    sub_0000000140C8C3E0Entry* pEnd;
};

struct MessageVector_1400A3710
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400A3710
};

struct sub_0000000140C8C3E0Strc
{
    void* pVTable;
    sub_0000000140C8C3E0Vector entries;
    char pad18[0x68 - 0x18];
    long long nIndex;
    char pad[0x78 - 0x68 - 8];
    _RTL_SRWLOCK lock;
};

// 0x0000000140C8C3E0
bool sub_0000000140C8C3E0(sub_0000000140C8C3E0Strc* p)
{
    AcquireSRWLockExclusive(&p->lock);
    if (!p->entries.pEnd)
        ((MessageVector_1400A3710*)(&p->entries))->Resize(1);
    bool bResult = p->entries.pBegin[p->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&p->lock);
    return bResult;
}
