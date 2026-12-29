struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Backoff_140ACDD30;
struct Entry_140ACD460
{
    unsigned int nKey;   // 0x00
    char pad04[0x4];
    Backoff_140ACDD30* pValue;   // 0x08
};

struct HashMap_140ACD460
{
    unsigned int* pBuckets;         // 0x00
    Entry_140ACD460* pEntries;      // 0x08
    unsigned int* pNext;            // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nBucketCount;      // 0x20
};

struct Owner_140ACD460
{
    char pad00[0x60];
    HashMap_140ACD460 tMap;         // 0x60
    char pad88[0x160 - 0x88];
    void* pLock;                    // 0x160
};

struct Backoff_140ACDD30
{
    char pad00[0x2C];
    unsigned int nRequests;                 // 0x2C
};
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140ACDD30(Backoff_140ACDD30* pThis, double dScale);   // 0x0000000140ACDD30

// Looks the key up in the hash map (murmur3 finalizer hash, chained through index lists) and returns its entry.
inline Entry_140ACD460* Find_140ACD460(HashMap_140ACD460* pMap, const unsigned int* pKey)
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

struct LockGuard_140ACD460
{
    _RTL_SRWLOCK* pLock;
    explicit LockGuard_140ACD460(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140ACD460() { ReleaseSRWLockExclusive(pLock); }
};

inline bool Good_140ACD460(unsigned int nStatus)
{
    return nStatus == 200 || nStatus == 204 || nStatus == 206;
}
// How much a response adds to the host's wait.
inline double Scale_140ACD460(unsigned int nStatus)
{
    const int nKind = (int)nStatus / 100;
    switch (nKind)
    {
    case 1:
        sub_0000000140B57020("tact", 4, "<>", 0, "Encountered informational (%u) HTTP response code in CdnKeyResolver. Treating this as a download failure.", nStatus);
        break;
    case 3:
        sub_0000000140B57020("tact", 4, "<>", 0, "Encountered redirect (%u) HTTP response code in CdnKeyResolver. Treating this as a download failure.", nStatus);
        return 1.0;
    case 4:
        if (nStatus == 401 || nStatus == 404 || nStatus == 416)
            return 5.0;
        break;
    case 5:
        if (nStatus == 500 || nStatus == 502 || nStatus == 503 || nStatus == 504)
            return 10.0;
        return 2.0;
    default:
        return 3.0;
    }
    return 1.0;
}
// An HTTP status, a number in a type of its own.
struct HttpStatus_140ACD460
{
    unsigned int nValue;                    // 0x00

    HttpStatus_140ACD460(unsigned int n) : nValue(n) {}
};
// Takes a finished request off the host's count and, when the answer isn't a good one, makes the host wait longer.
// 0x0000000140ACD460
void sub_0000000140ACD460(Owner_140ACD460* pThis, unsigned int nKey, HttpStatus_140ACD460 tStatus)
{
    LockGuard_140ACD460 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&pThis->pLock));
    Entry_140ACD460* pEntry = Find_140ACD460(&pThis->tMap, &nKey);
    if (pEntry)
    {
        Backoff_140ACDD30* const pBackoff = pEntry->pValue;
        --pBackoff->nRequests;
        if (tStatus.nValue == 200 || tStatus.nValue == 204 || tStatus.nValue == 206 || tStatus.nValue == 0) return;
        sub_0000000140ACDD30(pBackoff, Scale_140ACD460(tStatus.nValue));
    }
}
