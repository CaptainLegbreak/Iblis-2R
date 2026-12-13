struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct Element140C89A70
{
    char pUnused00[0x60];
    int nState;
    char pUnused64[0x4];
};
struct Pool140C89A70
{
    Element140C89A70* pData;
    long long nCapacity;
};
void sub_0000000140C93E30(Pool140C89A70* pPool, long long nCount);   // 0x0000000140C93E30
struct D2Object140C89A70Strc
{
    void* pUnused00;
    Pool140C89A70 Pool;
    char pUnused18[0x348];
    long long nIndex;
    char pUnused368[0x8];
    RTL_SRWLOCK Lock;
};

// Under the lock (reserving the pool on first use): whether the current element is in state 2.
// 0x0000000140C89A70
bool sub_0000000140C89A70(D2Object140C89A70Strc* pObject)
{
    AcquireSRWLockExclusive(&pObject->Lock);
    if (pObject->Pool.nCapacity == 0)
    {
        sub_0000000140C93E30(&pObject->Pool, 8);
    }
    bool bResult = pObject->Pool.pData[pObject->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&pObject->Lock);
    return bResult;
}
