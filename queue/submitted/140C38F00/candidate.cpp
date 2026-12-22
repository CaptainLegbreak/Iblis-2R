// Inserts a key and an owned pointer into a chained hash map (fmix64 hash) unless the key is there: a new node goes
// at the end of its bucket's chain and takes the pointer over. Returns the node's iterator (node, bucket, end of the
// bucket table, recomputed when the insert grew the table) and whether it inserted.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_140C38F00
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_140C38F00* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Hash_14057E9E0;
bool sub_000000014057E9E0(Hash_14057E9E0* pHash);   // 0x000000014057E9E0

struct Entry_140C38F00
{
    unsigned long long nKey;            // 0x00
    void* pValue;                       // 0x08
};

struct Node_140C38F00
{
    Node_140C38F00* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    void* pValue;                       // 0x10
};

struct Iterator_140C38F00
{
    Node_140C38F00* pNode;              // 0x00
    Node_140C38F00** ppBucket;          // 0x08
    Node_140C38F00** ppEnd;             // 0x10

    Iterator_140C38F00(Node_140C38F00* p, Node_140C38F00** pp, Node_140C38F00** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

struct InsertResult_140C38F00
{
    Iterator_140C38F00 tIt;             // 0x00
    bool bInserted;                     // 0x18

    InsertResult_140C38F00(const Iterator_140C38F00& it, bool b) : tIt(it), bInserted(b) {}
};

struct Map_140C38F00
{
    unsigned long long nBuckets;        // 0x00
    Node_140C38F00** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    InsertResult_140C38F00 Insert(Entry_140C38F00&& tEntry);
};

inline unsigned long long Hash_140C38F00(const unsigned long long& nKey)
{
    unsigned long long n = (nKey >> 33) ^ nKey;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x0000000140C38F00
InsertResult_140C38F00 Map_140C38F00::Insert(Entry_140C38F00&& tEntry)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBuckets);
    Node_140C38F00** ppSlot = &ppBuckets[Hash_140C38F00(tEntry.nKey) & (nBuckets - 1)];
    Node_140C38F00** ppLink = ppSlot;
    for (Node_140C38F00* p = *ppLink; p && tEntry.nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    if (Node_140C38F00* pFound = *ppLink)
        return InsertResult_140C38F00(Iterator_140C38F00(pFound, ppSlot, ppBuckets + nBuckets), false);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
    Node_140C38F00* pNode = (Node_140C38F00*)pfnAllocate(pAllocator, sizeof(Node_140C38F00), 16);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    void* pValue = tEntry.pValue;
    tEntry.pValue = nullptr;
    pNode->pValue = pValue;
    *ppLink = pNode;
    ++nSize;
    if (sub_000000014057E9E0((Hash_14057E9E0*)this))
        ppSlot = &ppBuckets[Hash_140C38F00(tEntry.nKey) & (nBuckets - 1)];
    return InsertResult_140C38F00(Iterator_140C38F00(pNode, ppSlot, ppBuckets + nBuckets), true);
}
