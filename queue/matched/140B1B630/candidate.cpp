// Inserts a key and an owned pointer into a chained hash map (fmix64 hash) unless the key is there: a new node goes
// at the end of its bucket's chain and takes the pointer over. Returns the node's iterator (node, bucket, end of the
// bucket table, recomputed when the insert grew the table) and whether it inserted.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_140B1B630
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_140B1B630* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashTable;
void sub_0000000140A1E3E0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140A1E3E0

struct Hash_1405BBDA0;
bool sub_0000000140A1E360(Hash_1405BBDA0* pHash);   // 0x0000000140A1E360

struct Entry_140B1B630
{
    unsigned long long nKey;            // 0x00
};

struct Node_140B1B630
{
    Node_140B1B630* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
};

struct Iterator_140B1B630
{
    Node_140B1B630* pNode;              // 0x00
    Node_140B1B630** ppBucket;          // 0x08
    Node_140B1B630** ppEnd;             // 0x10

    Iterator_140B1B630(Node_140B1B630* p, Node_140B1B630** pp, Node_140B1B630** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

struct InsertResult_140B1B630
{
    Iterator_140B1B630 tIt;             // 0x00
    bool bInserted;                     // 0x18

    InsertResult_140B1B630(const Iterator_140B1B630& it, bool b) : tIt(it), bInserted(b) {}
};

struct Map_140B1B630
{
    unsigned long long nBuckets;        // 0x00
    Node_140B1B630** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    InsertResult_140B1B630 Insert(Entry_140B1B630&& tEntry);
};

inline unsigned long long Hash_140B1B630(const unsigned long long& nKey)
{
    unsigned long long n = (nKey >> 33) ^ nKey;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x0000000140B1B630
InsertResult_140B1B630 Map_140B1B630::Insert(Entry_140B1B630&& tEntry)
{
    if (!ppBuckets)
        sub_0000000140A1E3E0_Rehash((BlzIntHashTable*)this, nBuckets);
    Node_140B1B630** ppSlot = &ppBuckets[Hash_140B1B630(tEntry.nKey) & (nBuckets - 1)];
    Node_140B1B630** ppLink = ppSlot;
    for (Node_140B1B630* p = *ppLink; p && tEntry.nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    if (Node_140B1B630* pFound = *ppLink)
        return InsertResult_140B1B630(Iterator_140B1B630(pFound, ppSlot, ppBuckets + nBuckets), false);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    Node_140B1B630* pNode = (Node_140B1B630*)pAllocator->pVtbl->Allocate(pAllocator, sizeof(Node_140B1B630), 16);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    *ppLink = pNode;
    ++nSize;
    if (sub_0000000140A1E360((Hash_1405BBDA0*)this))
        ppSlot = &ppBuckets[Hash_140B1B630(tEntry.nKey) & (nBuckets - 1)];
    return InsertResult_140B1B630(Iterator_140B1B630(pNode, ppSlot, ppBuckets + nBuckets), true);
}
