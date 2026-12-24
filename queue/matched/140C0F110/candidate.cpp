struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct Element140C0F110
{
    char pUnused00[0x58];
    int nState;
    char pUnused5C[0x4];
};
struct Vector_0000000140C193D0
{
    void sub_0000000140C18C20(unsigned long long nNewSize);   // 0x0000000140C18C20
    Element140C0F110* pData;
    long long nCapacity;
};
struct D2Object140C0F110Strc
{
    void* pUnused00;
    Vector_0000000140C193D0 Pool;
    char pUnused18[0x68];
    long long nIndex;
    char pUnused88[0x8];
    RTL_SRWLOCK Lock;
};

// Under the lock (reserving the pool on first use): whether the current element is in state 2.
// 0x0000000140C0F110
bool sub_0000000140C0F110(D2Object140C0F110Strc* pObject)
{
    AcquireSRWLockExclusive(&pObject->Lock);
    if (pObject->Pool.nCapacity == 0)
    {
        (&pObject->Pool)->sub_0000000140C18C20(1);
    }
    bool bResult = pObject->Pool.pData[pObject->nIndex].nState == 2;
    ReleaseSRWLockExclusive(&pObject->Lock);
    return bResult;
}
