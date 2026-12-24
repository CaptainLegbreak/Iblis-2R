// Finds the entry with a 16-byte key in one bucket of a chained hash table; -1 when absent or never allocated.
#include <cstring>

struct Key_0000000140AB5D10
{
    unsigned long long nLow;
    unsigned long long nHigh;
};
struct Entry_0000000140AB5D10
{
    Key_0000000140AB5D10 key;
    char unk0x10[0x18];
};
struct Table_0000000140AB5D10
{
    int* pBuckets;   // 0x00
    Entry_0000000140AB5D10* pEntries;   // 0x08
    int* pNext;   // 0x10
};

// 0x0000000140AB5D10
int sub_0000000140AB5D10(Table_0000000140AB5D10* pTable, const Key_0000000140AB5D10* pKey, unsigned int nBucket)
{
    if (!pTable->pBuckets)
        return -1;
    int nIndex = pTable->pBuckets[nBucket];
    while (nIndex != -1)
    {
        Entry_0000000140AB5D10* pEntry = &pTable->pEntries[(unsigned int)nIndex];
        if (memcmp(&pEntry->key, pKey, sizeof(Key_0000000140AB5D10)) == 0)
            break;
        nIndex = pTable->pNext[(unsigned int)nIndex];
    }
    return nIndex;
}
