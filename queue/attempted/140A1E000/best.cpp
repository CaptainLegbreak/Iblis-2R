#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashTable;
void sub_0000000140A1E3E0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140A1E3E0
struct Hash_1405BBDA0;
bool sub_0000000140A1E360(Hash_1405BBDA0* pHash);   // 0x0000000140A1E360

inline unsigned long long HashKey_140A1E000(const unsigned long long& nKey)
{
    unsigned long long n = (nKey >> 33) ^ nKey;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// A set of 64-bit keys in the same chained table (fmix64 hash)
struct SetNode_140A1E000
{
    SetNode_140A1E000* pNext;               // 0x00
    unsigned long long nKey;                // 0x08
};
struct Set_140A1E000
{
    unsigned long long nBucketCount;        // 0x00
    SetNode_140A1E000** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    // Copies bucket by bucket: the copy has the same bucket count, so every key stays in its bucket.
    Set_140A1E000(const Set_140A1E000& rOther)
    {
        nBucketCount = rOther.nBucketCount;
        nSize = rOther.nSize;
        ppBuckets = nullptr;
        fMaxLoadFactor = rOther.fMaxLoadFactor;
        sub_0000000140A1E3E0_Rehash((BlzIntHashTable*)this, nBucketCount);
        if (rOther.ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                SetNode_140A1E000** ppBucket = ppBuckets;
                for (SetNode_140A1E000* pOther = rOther.ppBuckets[i]; pOther; pOther = pOther->pNext)
                {
                    SetNode_140A1E000* pNode = (SetNode_140A1E000*)sub_0000000140BB4BD0()->Allocate(sizeof(SetNode_140A1E000), 0x10);
                    pNode->pNext = ppBucket[i];
                    pNode->nKey = pOther->nKey;
                    ppBucket[i] = pNode;
                }
            }
        }
    }
};

// The 0x1E8-byte value this map keeps under its 64-bit key
struct Value_140A1E000
{
    unsigned long long nKey;                // 0x00
    unsigned char nKind;                    // 0x08
    unsigned long long nUnknown10;          // 0x10
    char aData[0x1B8];                      // 0x18
    Set_140A1E000 tSet;                     // 0x1D0
};

struct Node_140A1E000
{
    Node_140A1E000* pNext;                  // 0x00
    Value_140A1E000 tValue;                 // 0x08
};

struct Iterator_140A1E000
{
    Node_140A1E000* pNode;                  // 0x00
    Node_140A1E000** ppBucket;              // 0x08
    Node_140A1E000** ppEnd;                 // 0x10

    Iterator_140A1E000(Node_140A1E000* p, Node_140A1E000** pp, Node_140A1E000** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

struct InsertResult_140A1E000
{
    Iterator_140A1E000 tIt;                 // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140A1E000(const Iterator_140A1E000& it, bool b) : tIt(it), bInserted(b) {}
};

struct Map_140A1E000
{
    unsigned long long nBuckets;            // 0x00
    Node_140A1E000** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    InsertResult_140A1E000 Insert(const Value_140A1E000& rValue);
};

// Inserts a copy of the value under its key unless the key is there; a new node goes at the end of its bucket's chain.
// Returns the node's iterator (recomputed when the insert grew the table) and whether it inserted.
// 0x0000000140A1E000
InsertResult_140A1E000 Map_140A1E000::Insert(const Value_140A1E000& rValue)
{
    const unsigned long long nHash = HashKey_140A1E000(rValue.nKey);
    if (!ppBuckets)
        sub_0000000140A1E3E0_Rehash((BlzIntHashTable*)this, nBuckets);
    Node_140A1E000** ppSlot = &ppBuckets[nHash & (nBuckets - 1)];
    Node_140A1E000** ppLink = ppSlot;
    for (Node_140A1E000* p = *ppLink; p && rValue.nKey != p->tValue.nKey; p = p->pNext)
        ppLink = &p->pNext;
    if (Node_140A1E000* pFound = *ppLink)
        return InsertResult_140A1E000(Iterator_140A1E000(pFound, ppSlot, ppBuckets + nBuckets), false);
    Node_140A1E000* pNode = (Node_140A1E000*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_140A1E000), 0x10);
    pNode->pNext = nullptr;
    new (&pNode->tValue) Value_140A1E000(rValue);
    *ppLink = pNode;
    ++nSize;
    if (sub_0000000140A1E360((Hash_1405BBDA0*)this))
        ppSlot = &ppBuckets[nHash & (nBuckets - 1)];
    return InsertResult_140A1E000(Iterator_140A1E000(pNode, ppSlot, ppBuckets + nBuckets), true);
}
