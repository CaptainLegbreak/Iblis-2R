struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct Element140C8AA40
{
    char pUnused00[0x58];
    int nState;
    char pUnused5C[0x4];
};
struct Pool140C8AA40
{
    Element140C8AA40* pData;
    long long nCapacity;
};
void sub_0000000140C94550(Pool140C8AA40* pPool, long long nCount);   // 0x0000000140C94550
struct D2Object140C8AA40Strc
{
    void* pUnused00;
    Pool140C8AA40 Pool;
    char pUnused18[0x68];
    long long nIndex;
    char pUnused88[0x8];
    RTL_SRWLOCK Lock;
};

// Under the lock (reserving the pool on first use): whether the current element is in state 2.
// 0x0000000140C8AA40
bool sub_0000000140C8AA40(D2Object140C8AA40Strc* pObject)
{
    AcquireSRWLockExclusive(&pObject->Lock);
    if (pObject->Pool.nCapacity == 0)
    {
        sub_0000000140C94550(&pObject->Pool, 1);
    }
    bool bResult = pObject->Pool.pData[pObject->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&pObject->Lock);
    return bResult;
}
