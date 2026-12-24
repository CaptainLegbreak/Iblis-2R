struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140ACD610
{
    unsigned int nKey;   // 0x00
    char pad04[0x4];
    void* pValue;        // 0x08
};

struct HashMap_140ACD610
{
    unsigned int* pBuckets;         // 0x00
    Entry_140ACD610* pEntries;      // 0x08
    unsigned int* pNext;            // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nBucketCount;      // 0x20
};

struct Owner_140ACD610
{
    char pad00[0x60];
    HashMap_140ACD610 tMap;         // 0x60
    char pad88[0x160 - 0x88];
    void* pLock;                    // 0x160
};

struct Backoff_140ACDD30;
void sub_0000000140ACDD30(Backoff_140ACDD30* pThis, double dScale);   // 0x0000000140ACDD30

// Looks the key up in the hash map (murmur3 finalizer hash, chained through index lists) and returns its entry.
inline Entry_140ACD610* Find_140ACD610(HashMap_140ACD610* pMap, const unsigned int* pKey)
{
    unsigned int nKey = *pKey;
    unsigned int nHash = nKey;
    nHash ^= nHash >> 16;
    nHash *= 0x85EBCA6B;
    nHash ^= nHash >> 13;
    nHash *= 0xC2B2AE35;
    unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
    if (!pMap->pBuckets)
    {
        return 0;
    }
    unsigned int nIndex = pMap->pBuckets[nSlot & (pMap->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        if (pMap->pEntries[nIndex].nKey == nKey)
            break;
        nIndex = pMap->pNext[nIndex];
    }
    if (nIndex == 0xFFFFFFFF)
        return 0;
    return pMap->pEntries + nIndex;
}

struct LockGuard_140ACD610
{
    _RTL_SRWLOCK* pLock;
    explicit LockGuard_140ACD610(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140ACD610() { ReleaseSRWLockExclusive(pLock); }
};

// 0x0000000140ACD610
void sub_0000000140ACD610(Owner_140ACD610* pThis, unsigned int nKey)
{
    LockGuard_140ACD610 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&pThis->pLock));
    Entry_140ACD610* pEntry = Find_140ACD610(&pThis->tMap, &nKey);
    if (pEntry)
        sub_0000000140ACDD30((Backoff_140ACDD30*)pEntry->pValue, 5.0);
}
