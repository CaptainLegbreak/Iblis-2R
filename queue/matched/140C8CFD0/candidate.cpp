struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C8CFD0
{
    char pad0[0x30];
    int nState;                     // 0x30
    int n34;
};

struct MessageVector_140690300
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140690300
    Entry_140C8CFD0* pData;               // 0x00
    unsigned long long nCapacity;   // 0x08
};

struct Pool_140C8CFD0
{
    void* p0;
    MessageVector_140690300 tEntries;             // 0x08
    char pad18[0x1E0 - 0x18];
    unsigned long long nCurrent;    // 0x1E0
    char padIndex[0x1F0 - 0x1E0 - 8];
    _RTL_SRWLOCK tLock;             // 0x1F0
};


// Under the pool's lock, makes sure the entry array exists and tells whether the current entry is in state 2.
// 0x0000000140C8CFD0
bool sub_0000000140C8CFD0(Pool_140C8CFD0* pPool)
{
    AcquireSRWLockExclusive(&pPool->tLock);
    if (!pPool->tEntries.nCapacity)
        (&pPool->tEntries)->Resize(8);
    bool bResult = pPool->tEntries.pData[pPool->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pPool->tLock);
    return bResult;
}
