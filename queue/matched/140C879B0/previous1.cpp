struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_0000000140C879B0

{

    char pad0[0xa8];

    int nState;                     // 0xa8

    char padRest[0x4];

};

struct Array_0000000140C879B0

{

    Entry_0000000140C879B0* pData;

    unsigned long long nCapacity;

};

struct Pool_0000000140C879B0

{

    void* p0;

    Array_0000000140C879B0 tEntries;

    char pad18[0xb8];

    unsigned long long nCurrent;

    char padIndex[0x8];

    _RTL_SRWLOCK tLock;

};

void sub_0000000140C92BD0(Array_0000000140C879B0* pArray, unsigned long long nCount);   // 0x0000000140C92BD0
// iblis: differs the local pool array type

// Under the pool's lock, makes sure the entry array exists and tells whether the current entry is in state 2.
// 0x0000000140C879B0
bool sub_0000000140C879B0(Pool_0000000140C879B0* pPool)
{
    AcquireSRWLockExclusive(&pPool->tLock);
    if (!pPool->tEntries.nCapacity)
        sub_0000000140C92BD0(&pPool->tEntries, 1);
    bool bResult = pPool->tEntries.pData[pPool->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pPool->tLock);
    return bResult;
}
