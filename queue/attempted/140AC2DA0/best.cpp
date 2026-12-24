#include <cstring>

struct Key_140AC29D0
{
    unsigned int nData[4];      // 0x00

    bool operator==(const Key_140AC29D0& tOther) const
    {
        return memcmp(nData, tOther.nData, sizeof(nData)) == 0;
    }
};

struct Entry_140AC29D0
{
    Key_140AC29D0 tKey;         // 0x00
    char pad10[0x10];
    unsigned char* pBits;       // 0x20
};

// A chained hash map: bucket heads (+0x08), entries (+0x10) and chain links (+0x18) end in -1; the bucket count
// (+0x28) is a power of two.
struct Map_140AC29D0
{
    void* p00;                  // 0x00
    unsigned int* pBuckets;     // 0x08
    Entry_140AC29D0* pEntries;  // 0x10
    unsigned int* pNext;        // 0x18
    unsigned long long nCount;  // 0x20
    unsigned int nBucketCount;  // 0x28

    unsigned int FindIndex(const Key_140AC29D0& tKey)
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

    Entry_140AC29D0* Find(const Key_140AC29D0& tKey)
    {
        unsigned int nIndex = FindIndex(tKey);
        if (nIndex == 0xFFFFFFFF)
            return nullptr;
        return &pEntries[nIndex];
    }
};

struct Range_140AC29D0
{
    unsigned int nStart;        // 0x00
    unsigned int nEnd;          // 0x04
};

struct Run_140AC29D0
{
    unsigned int nStart;        // 0x00
    unsigned int nLength;       // 0x04
};

static __forceinline bool IsSet(const unsigned char* pBits, unsigned long long nIndex)
{
    return (pBits[nIndex >> 3] & (0x80 >> (nIndex & 7))) != 0;
}

unsigned int sub_0000000140AC29D0(Map_140AC29D0* pThis, const Key_140AC29D0* pKey, Run_140AC29D0* pRuns, unsigned int nMax, const Range_140AC29D0* pRange);   // 0x0000000140AC29D0

extern const Key_140AC29D0 g_00000001415C1218;   // 0x00000001415C1218

struct Info_140AC2DA0
{
    unsigned long long a[5];                // 0x00
};

struct Result_140AC2DA0
{
    char unk0x00[0x48];
    int nState;                             // 0x48  0: unknown, 1: partly present, 2: all present
    char unk0x4C[4];
    Info_140AC2DA0 tInfo;                   // 0x50
};

struct Map_140AC2DA0 : Map_140AC29D0
{
    bool sub_0000000140AC2DA0(const Key_140AC29D0* pKeys, unsigned int nKeys, Result_140AC2DA0* pResults);
};

// For each key, clears its result and says whether the map holds all of its data (one run over the whole length),
// part of it, or nothing.
// 0x0000000140AC2DA0
bool Map_140AC2DA0::sub_0000000140AC2DA0(const Key_140AC29D0* pKeys, unsigned int nKeys, Result_140AC2DA0* pResults)
{
    for (unsigned long long n = nKeys; n; --n, ++pKeys, ++pResults)
    {
        pResults->tInfo = Info_140AC2DA0();
        int nState = 0;
        if (!(*pKeys == g_00000001415C1218))
        {
            Entry_140AC29D0* pEntry = Find(*pKeys);
            if (pEntry)
            {
                Range_140AC29D0 tRange = { 0, *(unsigned int*)&pEntry->pad10[0] };
                Run_140AC29D0 tRun;
                if (sub_0000000140AC29D0(this, pKeys, &tRun, 1, &tRange) == 1 && tRun.nStart == 0 && tRun.nLength == *(unsigned int*)&pEntry->pad10[0])
                    nState = 2;
                else
                    nState = 1;
            }
        }
        pResults->nState = nState;
    }
    return false;
}
