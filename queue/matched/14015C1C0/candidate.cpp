// Returns the active entry under the lock; the first call marks the entry at the current index as started.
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

struct Object_14015C1C0
{
    void* p0;                           // 0x00
    D2Array140C8C770Strc tEntries;      // 0x08
    char pad0x18[0x68 - 0x18];
    long long nActive;                  // 0x68
    _RTL_SRWLOCK tLock;                 // 0x70
    bool bStarted;                      // 0x78
};

struct MessageVector_14015C260
{
    void Resize(unsigned long long nNewSize);   // 0x000000014015C260
};

// 0x000000014015C1C0
void* sub_000000014015C1C0(void* pEntry)
{
    Object_14015C1C0* pThis = (Object_14015C1C0*)pEntry;
    AcquireSRWLockExclusive(&pThis->tLock);
    if (pThis->tEntries.nSize == 0)
        ((MessageVector_14015C260*)(&pThis->tEntries))->Resize(1);
    D2Entry140C8C770Strc* pResult;
    if (pThis->bStarted)
    {
        pResult = &pThis->tEntries.pData[pThis->nActive];
    }
    else
    {
        if (pThis->tEntries.nSize == 0)
            ((MessageVector_14015C260*)(&pThis->tEntries))->Resize(1);
        pResult = &pThis->tEntries.pData[pThis->nActive];
        pThis->bStarted = true;
        pResult->nState = 1;
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
    return pResult;
}
