// Inserts a key and an owned pointer into a chained hash map (fmix64 hash) unless the key is there: a new node goes
// at the end of its bucket's chain and takes the pointer over. Returns the node's iterator (node, bucket, end of the
// bucket table, recomputed when the insert grew the table) and whether it inserted.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_140AA1760
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_140AA1760* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct BlzIntHashTable;
void sub_00000001409AB7D0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x00000001409AB7D0

struct Hash_14054D2D0;
bool sub_00000001409AB750(Hash_14054D2D0* pHash);   // 0x00000001409AB750

struct Entry_140AA1760
{
    unsigned long long nKey;            // 0x00
};

struct Node_140AA1760
{
    Node_140AA1760* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
};

struct Iterator_140AA1760
{
    Node_140AA1760* pNode;              // 0x00
    Node_140AA1760** ppBucket;          // 0x08
    Node_140AA1760** ppEnd;             // 0x10

    Iterator_140AA1760(Node_140AA1760* p, Node_140AA1760** pp, Node_140AA1760** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

struct InsertResult_140AA1760
{
    Iterator_140AA1760 tIt;             // 0x00
    bool bInserted;                     // 0x18

    InsertResult_140AA1760(const Iterator_140AA1760& it, bool b) : tIt(it), bInserted(b) {}
};

struct Map_140AA1760
{
    unsigned long long nBuckets;        // 0x00
    Node_140AA1760** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    InsertResult_140AA1760 Insert(Entry_140AA1760&& tEntry);
};

inline unsigned long long Hash_140AA1760(const unsigned long long& nKey)
{
    unsigned long long n = (nKey >> 33) ^ nKey;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x0000000140AA1760
InsertResult_140AA1760 Map_140AA1760::Insert(Entry_140AA1760&& tEntry)
{
    if (!ppBuckets)
        sub_00000001409AB7D0_Rehash((BlzIntHashTable*)this, nBuckets);
    Node_140AA1760** ppSlot = &ppBuckets[Hash_140AA1760(tEntry.nKey) & (nBuckets - 1)];
    Node_140AA1760** ppLink = ppSlot;
    for (Node_140AA1760* p = *ppLink; p && tEntry.nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    if (Node_140AA1760* pFound = *ppLink)
        return InsertResult_140AA1760(Iterator_140AA1760(pFound, ppSlot, ppBuckets + nBuckets), false);
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    Node_140AA1760* pNode = (Node_140AA1760*)pAllocator->pVtbl->Allocate(pAllocator, sizeof(Node_140AA1760), 16);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    *ppLink = pNode;
    ++nSize;
    if (sub_00000001409AB750((Hash_14054D2D0*)this))
        ppSlot = &ppBuckets[Hash_140AA1760(tEntry.nKey) & (nBuckets - 1)];
    return InsertResult_140AA1760(Iterator_140AA1760(pNode, ppSlot, ppBuckets + nBuckets), true);
}
