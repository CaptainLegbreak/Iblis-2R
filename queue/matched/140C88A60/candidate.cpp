struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct Element140C88A60
{
    char pUnused00[0x30];
    int nState;
    char pUnused34[0x4];
};
struct Pool140C88A60
{
    Element140C88A60* pData;
    long long nCapacity;
};
void sub_0000000140C93830(Pool140C88A60* pPool, long long nCount);   // 0x0000000140C93830
struct D2Object140C88A60Strc
{
    void* pUnused00;
    Pool140C88A60 Pool;
    char pUnused18[0x1C8];
    long long nIndex;
    char pUnused1E8[0x8];
    RTL_SRWLOCK Lock;
};

// Under the lock (reserving the pool on first use): whether the current element is in state 2.
// 0x0000000140C88A60
bool sub_0000000140C88A60(D2Object140C88A60Strc* pObject)
{
    AcquireSRWLockExclusive(&pObject->Lock);
    if (pObject->Pool.nCapacity == 0)
    {
        sub_0000000140C93830(&pObject->Pool, 8);
    }
    bool bResult = pObject->Pool.pData[pObject->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&pObject->Lock);
    return bResult;
}
