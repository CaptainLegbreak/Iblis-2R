// 0x0000000140AC2950  looks up a 16-byte key in a chained hash table; passes the entry's object and value on, or returns false when absent

#include <cstring>

struct Key_140AC2950
{
    unsigned long long nLow;                         // +0x00
    unsigned long long nHigh;                        // +0x08
};

struct Entry_140AC2950
{
    Key_140AC2950 tKey;                              // +0x00
    int nValue;                                      // +0x10
    char aUnk14[0x0C];
    void* pObject;                                   // +0x20
};

struct Table_140AC2950
{
    void* pUnk00;
    unsigned int* pBuckets;                          // +0x08
    Entry_140AC2950* pEntries;                       // +0x10
    unsigned int* pNext;                             // +0x18
    char aUnk20[0x08];
    int nBucketCount;                                // +0x28
};

static inline unsigned int FindIndex(Table_140AC2950* pTable, const Key_140AC2950* pKey)
{
    if (!pTable->pBuckets)
        return 0xFFFFFFFF;
    unsigned int nIndex = pTable->pBuckets[(unsigned int)pKey->nLow & (unsigned long long)(unsigned int)(pTable->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        const Entry_140AC2950* pEntry = &pTable->pEntries[nIndex];
        if (memcmp(&pEntry->tKey, pKey, sizeof(Key_140AC2950)) == 0)
            return nIndex;
        nIndex = pTable->pNext[nIndex];
    }
    return 0xFFFFFFFF;
}

bool sub_0000000140AC27A0(void* pObject, int nFlags, int nValue);   // 0x0000000140AC27A0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140AC2950
bool sub_0000000140AC2950(Table_140AC2950* pTable, const Key_140AC2950* pKey)
{
    unsigned int nIndex = FindIndex(pTable, pKey);
    Entry_140AC2950* pEntry = nIndex != 0xFFFFFFFF ? &pTable->pEntries[nIndex] : nullptr;
    if (!pEntry)
        return false;
    return sub_0000000140AC27A0(pEntry->pObject, 0, pEntry->nValue);
}
