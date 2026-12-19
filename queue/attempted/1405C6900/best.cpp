// Copy-constructs a chained hash map in place: copies the header and the table settings, allocates the buckets,
// then copies every node of every source bucket to the front of the same bucket.
struct BlzIntHashTable { unsigned long long nBucketCount; void** ppBuckets; unsigned long long nSize; float fMaxLoadFactor; };
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long); // 0x140097090

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x140BB4BD0
struct VTable_00000001405C6900 { void* unused; void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long); };

struct Pair_00000001405C6900
{
    float fA;
    float fB;
};

struct Node_00000001405C6900
{
    Node_00000001405C6900* pNext;   // 0x00
    Pair_00000001405C6900 tKey;     // 0x08
    int nValue;                     // 0x10
};

struct Table_00000001405C6900
{
    unsigned long long nBucketCount;        // 0x00
    Node_00000001405C6900** ppBuckets;      // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct Map_00000001405C6900
{
    void* pHeader;                          // 0x00
    Table_00000001405C6900 tTable;          // 0x08
};

// 0x00000001405C6900
void sub_00000001405C6900(void* pAllocator, Map_00000001405C6900* pDest, const Map_00000001405C6900* pSource)
{
    pDest->pHeader = pSource->pHeader;
    Table_00000001405C6900* pTable = &pDest->tTable;
    pTable->nBucketCount = pSource->tTable.nBucketCount;
    pTable->nSize = pSource->tTable.nSize;
    pTable->ppBuckets = 0;
    pTable->fMaxLoadFactor = pSource->tTable.fMaxLoadFactor;
    sub_0000000140097090_Rehash(reinterpret_cast<BlzIntHashTable*>(pTable), pTable->nBucketCount);
    if (!pSource->tTable.ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTable->nBucketCount; ++i)
    {
        Node_00000001405C6900** ppBuckets = pTable->ppBuckets;
        for (const Node_00000001405C6900* pNode = pSource->tTable.ppBuckets[i]; pNode; pNode = pNode->pNext)
        {
            IAllocator_415AEB00* pAlloc = sub_0000000140BB4BD0();
            auto pfnAllocate = (*reinterpret_cast<VTable_00000001405C6900**>(pAlloc))->Allocate;
            Node_00000001405C6900* pCopy = static_cast<Node_00000001405C6900*>(pfnAllocate(pAlloc, sizeof(Node_00000001405C6900), 16));
            pCopy->pNext = ppBuckets[i];
            pCopy->tKey = pNode->tKey;
            pCopy->nValue = pNode->nValue;
            ppBuckets[i] = pCopy;
        }
    }
}
