// Inserts a key and an owned pointer into a chained hash map (fmix64 hash) unless the key is there: a new node goes
// at the end of its bucket's chain and takes the pointer over. Returns the node's iterator (node, bucket, end of the
// bucket table, recomputed when the insert grew the table) and whether it inserted.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_140BBDED0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_140BBDED0* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Hash_14050FFD0;
bool sub_000000014050FFD0(Hash_14050FFD0* pHash);   // 0x000000014050FFD0

struct Entry_140BBDED0
{
    unsigned long long nKey;            // 0x00
    void* pValue;                       // 0x08
};

struct Node_140BBDED0
{
    Node_140BBDED0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    void* pValue;                       // 0x10
};

struct Iterator_140BBDED0
{
    Node_140BBDED0* pNode;              // 0x00
    Node_140BBDED0** ppBucket;          // 0x08
    Node_140BBDED0** ppEnd;             // 0x10

    Iterator_140BBDED0(Node_140BBDED0* p, Node_140BBDED0** pp, Node_140BBDED0** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

struct InsertResult_140BBDED0
{
    Iterator_140BBDED0 tIt;             // 0x00
    bool bInserted;                     // 0x18

    InsertResult_140BBDED0(const Iterator_140BBDED0& it, bool b) : tIt(it), bInserted(b) {}
};

struct Map_140BBDED0
{
    unsigned long long nBuckets;        // 0x00
    Node_140BBDED0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    InsertResult_140BBDED0 Insert(Entry_140BBDED0&& tEntry);
};

inline unsigned long long Hash_140BBDED0(const unsigned long long& nKey)
{
    unsigned long long n = (nKey >> 33) ^ nKey;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x0000000140BBDED0
InsertResult_140BBDED0 Map_140BBDED0::Insert(Entry_140BBDED0&& tEntry)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
    Node_140BBDED0** ppSlot = &ppBuckets[Hash_140BBDED0(tEntry.nKey) & (nBuckets - 1)];
    Node_140BBDED0** ppLink = ppSlot;
    for (Node_140BBDED0* p = *ppLink; p && tEntry.nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    if (Node_140BBDED0* pFound = *ppLink)
        return InsertResult_140BBDED0(Iterator_140BBDED0(pFound, ppSlot, ppBuckets + nBuckets), false);
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
    Node_140BBDED0* pNode = (Node_140BBDED0*)pfnAllocate(pAllocator, sizeof(Node_140BBDED0), 16);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    void* pValue = tEntry.pValue;
    tEntry.pValue = nullptr;
    pNode->pValue = pValue;
    *ppLink = pNode;
    ++nSize;
    if (sub_000000014050FFD0((Hash_14050FFD0*)this))
        ppSlot = &ppBuckets[Hash_140BBDED0(tEntry.nKey) & (nBuckets - 1)];
    return InsertResult_140BBDED0(Iterator_140BBDED0(pNode, ppSlot, ppBuckets + nBuckets), true);
}
