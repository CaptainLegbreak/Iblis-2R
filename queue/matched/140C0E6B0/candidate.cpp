struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct Element140C0E6B0
{
    char pUnused00[0x60];
    int nState;
    char pUnused64[0x4];
};
struct MessageVector_140C18760
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C18760
    Element140C0E6B0* pData;
    long long nCapacity;
};
struct D2Object140C0E6B0Strc
{
    void* pUnused00;
    MessageVector_140C18760 Pool;
    char pUnused18[0x70];
    long long nIndex;
    char pUnused90[0x8];
    RTL_SRWLOCK Lock;
};

// Under the lock (reserving the pool on first use): whether the current element is in state 2.
// 0x0000000140C0E6B0
bool sub_0000000140C0E6B0(D2Object140C0E6B0Strc* pObject)
{
    AcquireSRWLockExclusive(&pObject->Lock);
    if (pObject->Pool.nCapacity == 0)
    {
        (&pObject->Pool)->Resize(1);
    }
    bool bResult = pObject->Pool.pData[pObject->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&pObject->Lock);
    return bResult;
}
