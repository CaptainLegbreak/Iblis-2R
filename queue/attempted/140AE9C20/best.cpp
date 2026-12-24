// Removes a key from a hash map of 64-bit keys (swap-with-last removal), then wakes a waiter
// once the map is empty.

typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE hSemaphore, long nReleaseCount, long* pPreviousCount);

struct Lookup_140AE9C20
{
    unsigned int nIndex;
    unsigned int* pLink;
};

struct Entry_140AE9C20
{
    unsigned long long nKey;
    unsigned long long nValue;
};

inline unsigned long long Mix_140AE9C20(unsigned long long h)
{
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    return (unsigned int)h ^ (h >> 33);
}

struct Map_140AE9C20
{
    unsigned int* pBuckets;         // 0x00
    Entry_140AE9C20* pEntries;      // 0x08
    unsigned int* pNext;            // 0x10
    char unk18[8];
    unsigned int nBuckets;          // 0x20
    unsigned int nCount;            // 0x24

    __declspec(noinline) Lookup_140AE9C20 sub_0000000140ABA480(const unsigned long long& rKey);

    void Remove(const unsigned long long& rKey)
    {
        if (!pBuckets)
            return;
        Lookup_140AE9C20 tFound = sub_0000000140ABA480(rKey);
        unsigned int nIndex = tFound.nIndex;
        if (nIndex == -1u)
            return;
        *tFound.pLink = pNext[nIndex];
        Entry_140AE9C20* pData = pEntries;
        unsigned int nLast = nCount - 1;
        nCount = nLast;
        if (nIndex == nLast)
            return;
        unsigned long long nKey = pData[nLast].nKey;
        unsigned int* pLink = &pBuckets[Mix_140AE9C20(nKey) & (nBuckets - 1)];
        unsigned int i = *pLink;
        while (i != -1u && pData[i].nKey != nKey)
        {
            pLink = &pNext[i];
            i = *pLink;
        }
        pData[nIndex] = pData[nLast];
        *pLink = nIndex;
        pNext[nIndex] = pNext[nCount];
    }
};

// 0x0000000140ABA480
Lookup_140AE9C20 Map_140AE9C20::sub_0000000140ABA480(const unsigned long long& rKey)
{
    unsigned long long nKey = rKey;
    unsigned int* pLink = &pBuckets[Mix_140AE9C20(nKey) & (nBuckets - 1)];
    unsigned int nIndex = *pLink;
    while (nIndex != -1u && pEntries[nIndex].nKey != nKey)
    {
        pLink = &pNext[nIndex];
        nIndex = *pLink;
    }
    return { nIndex, pLink };
}

struct Owner_140AE9C20
{
    char aPad00[0x12];
    bool bWaiting;                  // 0x12
    char aPad13[0x40 - 0x13];
    HANDLE hSemaphore;              // 0x40
    Map_140AE9C20 tMap;             // 0x48

    void Remove(unsigned long long nKey);
};

// 0x0000000140AE9C20
void Owner_140AE9C20::Remove(unsigned long long nKey)
{
    tMap.Remove(nKey);
    if (bWaiting && tMap.nCount == 0)
    {
        bWaiting = false;
        return (void)ReleaseSemaphore(hSemaphore, 1, 0);
    }
}
