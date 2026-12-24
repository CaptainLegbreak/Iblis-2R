#include <cstring>

struct Key_140AC2B30
{
    unsigned int nData[4];      // 0x00

    bool operator==(const Key_140AC2B30& tOther) const
    {
        return memcmp(nData, tOther.nData, sizeof(nData)) == 0;
    }
};

struct Entry_140AC2B30
{
    Key_140AC2B30 tKey;         // 0x00
    char pad10[0x10];
    unsigned char* pBits;       // 0x20
};

// A chained hash map: bucket heads (+0x08), entries (+0x10) and chain links (+0x18) end in -1; the bucket count
// (+0x28) is a power of two.
struct Map_140AC2B30
{
    void* p00;                  // 0x00
    unsigned int* pBuckets;     // 0x08
    Entry_140AC2B30* pEntries;  // 0x10
    unsigned int* pNext;        // 0x18
    unsigned long long nCount;  // 0x20
    unsigned int nBucketCount;  // 0x28

    unsigned int FindIndex(const Key_140AC2B30& tKey)
    {
        if (!pBuckets)
            return 0xFFFFFFFF;
        unsigned int nIndex = pBuckets[(nBucketCount - 1) & tKey.nData[0]];
        while (nIndex != 0xFFFFFFFF)
        {
            if (pEntries[nIndex].tKey == tKey)
                return nIndex;
            nIndex = pNext[nIndex];
        }
        return 0xFFFFFFFF;
    }

    Entry_140AC2B30* Find(const Key_140AC2B30& tKey)
    {
        unsigned int nIndex = FindIndex(tKey);
        if (nIndex == 0xFFFFFFFF)
            return nullptr;
        return &pEntries[nIndex];
    }
};

struct Range_140AC2B30
{
    unsigned int nStart;        // 0x00
    unsigned int nEnd;          // 0x04
};

struct Run_140AC2B30
{
    unsigned int nStart;        // 0x00
    unsigned int nLength;       // 0x04
};

static __forceinline bool IsSet(const unsigned char* pBits, unsigned long long nIndex)
{
    return (pBits[nIndex >> 3] & (0x80 >> (nIndex & 7))) != 0;
}

// Collects the runs of clear bits of the key's bitmap inside the range, up to nMax runs; returns how many.
// 0x0000000140AC2B30
unsigned int sub_0000000140AC2B30(Map_140AC2B30* pThis, const Key_140AC2B30* pKey, Run_140AC2B30* pRuns, unsigned int nMax, const Range_140AC2B30* pRange)
{
    Entry_140AC2B30* pEntry = pThis->Find(*pKey);
    if (!pEntry)
        return 0;
    unsigned int nRuns = 0;
    unsigned int i = pRange->nStart;
    while (i < pRange->nEnd && nRuns < nMax)
    {
        unsigned int j = i;
        while (j < pRange->nEnd && !IsSet(pEntry->pBits, j))
            ++j;
        if (j > i)
        {
            pRuns[nRuns].nStart = i;
            pRuns[nRuns].nLength = j - i;
            ++nRuns;
            i = j;
        }
        while (i < pRange->nEnd && IsSet(pEntry->pBits, i))
            ++i;
    }
    return nRuns;
}
