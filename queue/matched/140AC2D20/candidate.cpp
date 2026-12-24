// 0x0000000140AC2D20  looks up a 16-byte key in a chained hash table; writes the entry's value and returns 0, or returns 6 when absent


#include <cstring>

struct Key_140AC2D20
{
    unsigned long long nLow;                         // +0x00
    unsigned long long nHigh;                        // +0x08
};

struct Entry_140AC2D20
{
    Key_140AC2D20 tKey;                              // +0x00
    int nValue;                                      // +0x10
    char aUnk14[0x14];
};

struct Table_140AC2D20
{
    void* pUnk00;
    unsigned int* pBuckets;                          // +0x08
    Entry_140AC2D20* pEntries;                       // +0x10
    unsigned int* pNext;                             // +0x18
    char aUnk20[0x08];
    int nBucketCount;                                // +0x28
};

static inline unsigned int FindIndex(Table_140AC2D20* pTable, const Key_140AC2D20* pKey)
{
    if (!pTable->pBuckets)
        return 0xFFFFFFFF;
    unsigned int nIndex = pTable->pBuckets[(unsigned int)pKey->nLow & (unsigned long long)(unsigned int)(pTable->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        const Entry_140AC2D20* pEntry = &pTable->pEntries[nIndex];
        if (memcmp(&pEntry->tKey, pKey, sizeof(Key_140AC2D20)) == 0)
            return nIndex;
        nIndex = pTable->pNext[nIndex];
    }
    return 0xFFFFFFFF;
}

// 0x0000000140AC2D20
unsigned char sub_0000000140AC2D20(Table_140AC2D20* pTable, const Key_140AC2D20* pKey, int* pValue)
{
    unsigned int nIndex = FindIndex(pTable, pKey);
    Entry_140AC2D20* pEntry = nIndex != 0xFFFFFFFF ? &pTable->pEntries[nIndex] : nullptr;
    if (!pEntry)
        return 6;
    *pValue = pEntry->nValue;
    return 0;
}
