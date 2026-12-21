// Under the shared lock, looks up the job for nKey; true when there is none or its event is already signalled.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

struct Job_140B75720
{
    char pad00[0x28];
    void* hDone;                            // 0x28
};

struct Entry_140B75720
{
    unsigned long long nKey;                // 0x00
    Job_140B75720* pJob;                    // 0x08
};

static inline unsigned long long Hash_140B75720(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

struct Index_140B75720
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B75720* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    Entry_140B75720* Find(unsigned long long nKey)
    {
        if (!pBuckets)
            return nullptr;
        unsigned int nIndex = pBuckets[(unsigned int)Hash_140B75720(nKey) & (nBuckets - 1)];
        while (nIndex != 0xFFFFFFFF)
        {
            if (pEntries[nIndex].nKey == nKey)
                return &pEntries[nIndex];
            nIndex = pNext[nIndex];
        }
        return nullptr;
    }
};

struct Jobs_140B75720
{
    char pad00[0x38];
    _RTL_SRWLOCK tLock;                     // 0x38
    Index_140B75720 tIndex;                 // 0x40
};

// 0x0000000140B75720
bool sub_0000000140B75720(Jobs_140B75720* pThis, unsigned long long nKey)
{
    AcquireSRWLockShared(&pThis->tLock);
    Entry_140B75720* pEntry = pThis->tIndex.Find(nKey);
    if (pEntry)
    {
        Job_140B75720* pJob = pEntry->pJob;
        ReleaseSRWLockShared(&pThis->tLock);
        if (!pJob)
            return true;
        return WaitForSingleObject(pJob->hDone, 0) == 0;
    }
    ReleaseSRWLockShared(&pThis->tLock);
    return true;
}
