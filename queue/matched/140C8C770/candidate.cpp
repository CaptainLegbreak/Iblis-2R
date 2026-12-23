struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct D2Entry140C8C770Strc
{
    char pad0x00[0x38];
    int nState;                         // 0x38
    char pad0x3C[0x40 - 0x3C];
};

struct D2Array140C8C770Strc
{
    D2Entry140C8C770Strc* pData;        // 0x00
    long long nSize;                    // 0x08
};

struct D2Object140C8C770Strc
{
    void* p0;                           // 0x00
    D2Array140C8C770Strc tEntries;      // 0x08
    char pad0x18[0x60 - 0x18];
    long long nCurrent;                 // 0x60
    char pad0x68[0x70 - 0x68];
    _RTL_SRWLOCK tLock;                 // 0x70
};

struct MessageVector_14015C260
{
    void Resize(unsigned long long nNewSize);   // 0x000000014015C260
};

// 0x0000000140C8C770
bool sub_0000000140C8C770(D2Object140C8C770Strc* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    if (pObject->tEntries.nSize == 0)
    {
        ((MessageVector_14015C260*)(&pObject->tEntries))->Resize(1);
    }
    bool bResult = pObject->tEntries.pData[pObject->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bResult;
}
