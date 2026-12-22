// Returns the active entry under the lock; the first call marks the entry at the current index as started.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C892B0Entry
{
    char pad0[0x38];
    int nState;
    char pad[0x40 - 0x38 - 4];
};

struct sub_0000000140C892B0Vector
{
    sub_0000000140C892B0Entry* pBegin;
    sub_0000000140C892B0Entry* pEnd;
};

struct MessageVector_140183050
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140183050
};

struct Object_140182E50
{
    void* pVTable;                          // 0x00
    sub_0000000140C892B0Vector entries;     // 0x08
    char pad18[0x68 - 0x18];
    long long nActive;                      // 0x68
    _RTL_SRWLOCK lock;                      // 0x70
    bool bStarted;                          // 0x78
};

// 0x0000000140182E50
void* sub_0000000140182E50(Object_140182E50* pThis)
// iblis: differs the tree's callers declare it without the object pointer, which LTCG leaves in rcx
{
    AcquireSRWLockExclusive(&pThis->lock);
    if (!pThis->entries.pEnd)
        ((MessageVector_140183050*)(&pThis->entries))->Resize(1);
    sub_0000000140C892B0Entry* pResult;
    if (pThis->bStarted)
    {
        pResult = &pThis->entries.pBegin[pThis->nActive];
    }
    else
    {
        if (!pThis->entries.pEnd)
            ((MessageVector_140183050*)(&pThis->entries))->Resize(1);
        pResult = &pThis->entries.pBegin[pThis->nActive];
        pThis->bStarted = true;
        pResult->nState = 1;
    }
    ReleaseSRWLockExclusive(&pThis->lock);
    return pResult;
}
