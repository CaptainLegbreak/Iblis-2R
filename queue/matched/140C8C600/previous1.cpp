// Under the object's lock, makes sure the entry array exists, then reports whether the current entry's state is 2.

struct SRWLOCK_0000000140C8C600
{
    void* pPtr;
};

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_0000000140C8C600* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_0000000140C8C600* pLock);

struct Entry_0000000140C8C600
{
    unsigned char aUnknown00[0x28];
    int nState;
    int nUnknown2C;
};

struct Array_0000000140C8C600
{
    Entry_0000000140C8C600* pEntries;
    unsigned long long nCount;
};

void Array_0000000140C8C600_Grow(Array_0000000140C8C600* pArray, unsigned long long nCount); // 0x000000014006ABD0

struct Object_0000000140C8C600
{
    void* pUnknown00;
    Array_0000000140C8C600 tEntries;
    unsigned char aUnknown18[0x1A0 - 0x18];
    unsigned long long nCurrent;
    unsigned char aUnknown1A8[0x08];
    SRWLOCK_0000000140C8C600 tLock;
};

// 0x0000000140C8C600
bool sub_0000000140C8C600(Object_0000000140C8C600* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (pThis->tEntries.nCount == 0)
        Array_0000000140C8C600_Grow(&pThis->tEntries, 8);
    const bool bResult = pThis->tEntries.pEntries[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
