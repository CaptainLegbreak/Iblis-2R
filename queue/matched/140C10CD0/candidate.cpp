// Under the object's lock, makes sure the entry array exists, then reports whether the current entry's state is 2.

struct SRWLOCK_0000000140C10CD0
{
    void* pPtr;
};

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_0000000140C10CD0* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_0000000140C10CD0* pLock);

struct Entry_0000000140C10CD0
{
    unsigned char aUnknown00[0x28];
    int nState;
    int nUnknown2C;
};

struct MessageVector_1400655A0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400655A0
    Entry_0000000140C10CD0* pEntries;
    unsigned long long nCount;
};


struct Object_0000000140C10CD0
{
    void* pUnknown00;
    MessageVector_1400655A0 tEntries;
    unsigned char aUnknown18[0x1A0 - 0x18];
    unsigned long long nCurrent;
    unsigned char aUnknown1A8[0x08];
    SRWLOCK_0000000140C10CD0 tLock;
};

// 0x0000000140C10CD0
bool sub_0000000140C10CD0(Object_0000000140C10CD0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (pThis->tEntries.nCount == 0)
        (&pThis->tEntries)->Resize(8);
    const bool bResult = pThis->tEntries.pEntries[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
