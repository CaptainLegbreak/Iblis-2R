extern "C" long _InterlockedDecrement(long volatile* pAddend);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
#pragma intrinsic(_InterlockedIncrement)
struct SRWLOCK_Win { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(SRWLOCK_Win* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(SRWLOCK_Win* pLock);

struct Region_140B32BF0
{
    virtual void Slot0();
    virtual void Destroy();             // slot 1
    long volatile nRefs;                // 0x08
    unsigned long long nBase;           // 0x10
    char pad18[0x38 - 0x18];
    unsigned int nOffset;               // 0x38
    unsigned int nSize;                 // 0x3C
};
int sub_0000000140B3FFA0(Region_140B32BF0* pRegion, void* pOut, int nSize, unsigned long long nAddress);   // 0x0000000140B3FFA0

struct Entry_140B32BF0
{
    char pad00[0x10];
    Region_140B32BF0* pRegion;          // 0x10
};

struct Map_140B32BF0
{
    char pad00[8];
    SRWLOCK_Win tLock;                  // 0x08
    char pad10[0x20 - 0x10];
    Entry_140B32BF0* pEntries;          // 0x20
    char pad28[0x3C - 0x28];
    unsigned int nEntries;              // 0x3C

    int Read(void* pOut, int nSize, unsigned long long nAddress);
};

// 0x0000000140B32BF0
int Map_140B32BF0::Read(void* pOut, int nSize, unsigned long long nAddress)
{
    if (!nAddress)
        return 0;
    AcquireSRWLockShared(&tLock);
    for (Entry_140B32BF0* pEntry = pEntries, *pEnd = pEntries + nEntries; pEntry != pEnd; ++pEntry)
    {
        Region_140B32BF0* pRegion = pEntry->pRegion;
        if (pRegion)
            _InterlockedIncrement(&pRegion->nRefs);
        unsigned long long nStart = pRegion->nBase + pRegion->nOffset;
        if (nAddress > nStart && nAddress < nStart + pRegion->nSize)
        {
            ReleaseSRWLockShared(&tLock);
            int nResult = sub_0000000140B3FFA0(pRegion, pOut, nSize, nAddress);
            if (_InterlockedDecrement(&pRegion->nRefs) == 0)
                pRegion->Destroy();
            return nResult;
        }
        if (_InterlockedDecrement(&pRegion->nRefs) == 0)
            pRegion->Destroy();
    }
    ReleaseSRWLockShared(&tLock);
    return 0;
}

