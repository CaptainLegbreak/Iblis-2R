// Finds the entry with a key in one bucket of a chained hash table; -1 when absent or never allocated.

#include <cstring>

struct Key_0000000140AF3110
{
    unsigned long long nId;
    unsigned char nType;
};
struct Entry_0000000140AF3110
{
    Key_0000000140AF3110 key;
};
struct Table_0000000140AF3110
{
    int* pBuckets;   // 0x00
    Entry_0000000140AF3110* pEntries;   // 0x08
    int* pNext;   // 0x10
};

// 0x0000000140AF3110
int sub_0000000140AF3110(Table_0000000140AF3110* pTable, const Key_0000000140AF3110* pKey, unsigned int nBucket)
{
    if (!pTable->pBuckets)
        return -1;
    int nIndex = pTable->pBuckets[nBucket];
    while (nIndex != -1)
    {
        Entry_0000000140AF3110* pEntry = &pTable->pEntries[(unsigned int)nIndex];
        if (memcmp(&pEntry->key, pKey, 9) == 0)
            break;
        nIndex = pTable->pNext[(unsigned int)nIndex];
    }
    return nIndex;
}
