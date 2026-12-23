struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140B47570
{
    unsigned int nKey;   // 0x00
    char pad04[0x4];
    void* pValue;        // 0x08
};

struct HashMap_140B47570
{
    unsigned int* pBuckets;         // 0x00
    Entry_140B47570* pEntries;      // 0x08
    unsigned int* pNext;            // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nBucketCount;      // 0x20
};

struct Owner_140B47570
{
    char pad00[0x60];
    HashMap_140B47570 tMap;         // 0x60
    char pad88[0x160 - 0x88];
    void* pLock;                    // 0x160
};

struct Backoff_140B47C90;
void sub_0000000140B47C90(Backoff_140B47C90* pThis, double dScale);   // 0x0000000140B47C90

// Looks the key up in the hash map (murmur3 finalizer hash, chained through index lists) and returns its entry.
inline Entry_140B47570* Find_140B47570(HashMap_140B47570* pMap, const unsigned int* pKey)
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

struct LockGuard_140B47570
{
    _RTL_SRWLOCK* pLock;
    explicit LockGuard_140B47570(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B47570() { ReleaseSRWLockExclusive(pLock); }
};

// 0x0000000140B47570
void sub_0000000140B47570(Owner_140B47570* pThis, unsigned int nKey)
{
    LockGuard_140B47570 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&pThis->pLock));
    Entry_140B47570* pEntry = Find_140B47570(&pThis->tMap, &nKey);
    if (pEntry)
        sub_0000000140B47C90((Backoff_140B47C90*)pEntry->pValue, 5.0);
}
