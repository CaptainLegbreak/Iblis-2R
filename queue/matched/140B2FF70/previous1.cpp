extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
#pragma intrinsic(memcmp)
// Finds the entry with a 16-byte key in one bucket of a chained hash table; -1 when absent or never allocated.
struct Key_0000000140B2FF70
{
    unsigned long long nLow;
    unsigned long long nHigh;
};
struct Entry_0000000140B2FF70
{
    Key_0000000140B2FF70 key;
    char unk0x10[0x18];
};
struct Table_0000000140B2FF70
{
    int* pBuckets;   // 0x00
    Entry_0000000140B2FF70* pEntries;   // 0x08
    int* pNext;   // 0x10
};

// 0x0000000140B2FF70
int sub_0000000140B2FF70(Table_0000000140B2FF70* pTable, const Key_0000000140B2FF70* pKey, unsigned int nBucket)
{
    if (!pTable->pBuckets)
        return -1;
    int nIndex = pTable->pBuckets[nBucket];
    while (nIndex != -1)
    {
        Entry_0000000140B2FF70* pEntry = &pTable->pEntries[(unsigned int)nIndex];
        if (memcmp(&pEntry->key, pKey, sizeof(Key_0000000140B2FF70)) == 0)
            break;
        nIndex = pTable->pNext[(unsigned int)nIndex];
    }
    return nIndex;
}
