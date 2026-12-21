struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_0000000140C8CE30

{

    char pad0[0x80];

    int nState;                     // 0x80

    char padRest[0x4];

};

struct Array_0000000140C8CE30

{

    Entry_0000000140C8CE30* pData;

    unsigned long long nCapacity;

};

struct Pool_0000000140C8CE30

{

    void* p0;

    Array_0000000140C8CE30 tEntries;

    char pad18[0x90];

    unsigned long long nCurrent;

    char padIndex[0x8];

    _RTL_SRWLOCK tLock;

};

void sub_000000014006B040(Array_0000000140C8CE30* pArray, unsigned long long nCount);   // 0x000000014006B040
// iblis: differs the local pool array type

// Under the pool's lock, makes sure the entry array exists and tells whether the current entry is in state 2.
// 0x0000000140C8CE30
bool sub_0000000140C8CE30(Pool_0000000140C8CE30* pPool)
{
    AcquireSRWLockExclusive(&pPool->tLock);
    if (!pPool->tEntries.nCapacity)
        sub_000000014006B040(&pPool->tEntries, 1);
    bool bResult = pPool->tEntries.pData[pPool->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pPool->tLock);
    return bResult;
}
