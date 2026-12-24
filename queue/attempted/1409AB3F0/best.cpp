#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct BlzIntHashTable;
void sub_00000001409AB7D0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x00000001409AB7D0
struct Hash_14054D2D0;
bool sub_00000001409AB750(Hash_14054D2D0* pHash);   // 0x00000001409AB750

inline unsigned long long HashKey_1409AB3F0(const unsigned long long& nKey)
{
    unsigned long long n = (nKey >> 33) ^ nKey;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// A set of 64-bit keys in the same chained table (fmix64 hash)
struct SetNode_1409AB3F0
{
    SetNode_1409AB3F0* pNext;               // 0x00
    unsigned long long nKey;                // 0x08
};
struct Set_1409AB3F0
{
    unsigned long long nBucketCount;        // 0x00
    SetNode_1409AB3F0** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    // Copies bucket by bucket: the copy has the same bucket count, so every key stays in its bucket.
    Set_1409AB3F0(const Set_1409AB3F0& rOther)
    {
        nBucketCount = rOther.nBucketCount;
        nSize = rOther.nSize;
        ppBuckets = nullptr;
        fMaxLoadFactor = rOther.fMaxLoadFactor;
        sub_00000001409AB7D0_Rehash((BlzIntHashTable*)this, nBucketCount);
        if (rOther.ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                SetNode_1409AB3F0** ppBucket = ppBuckets;
                for (SetNode_1409AB3F0* pOther = rOther.ppBuckets[i]; pOther; pOther = pOther->pNext)
                {
                    SetNode_1409AB3F0* pNode = (SetNode_1409AB3F0*)sub_0000000140B3AC60()->Allocate(sizeof(SetNode_1409AB3F0), 0x10);
                    pNode->pNext = ppBucket[i];
                    pNode->nKey = pOther->nKey;
                    ppBucket[i] = pNode;
                }
            }
        }
    }
};

// The 0x1E8-byte value this map keeps under its 64-bit key
struct Value_1409AB3F0
{
    unsigned long long nKey;                // 0x00
    unsigned char nKind;                    // 0x08
    unsigned long long nUnknown10;          // 0x10
    char aData[0x1B8];                      // 0x18
    Set_1409AB3F0 tSet;                     // 0x1D0
};

struct Node_1409AB3F0
{
    Node_1409AB3F0* pNext;                  // 0x00
    Value_1409AB3F0 tValue;                 // 0x08
};

struct Iterator_1409AB3F0
{
    Node_1409AB3F0* pNode;                  // 0x00
    Node_1409AB3F0** ppBucket;              // 0x08
    Node_1409AB3F0** ppEnd;                 // 0x10

    Iterator_1409AB3F0(Node_1409AB3F0* p, Node_1409AB3F0** pp, Node_1409AB3F0** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

struct InsertResult_1409AB3F0
{
    Iterator_1409AB3F0 tIt;                 // 0x00
    bool bInserted;                         // 0x18

    InsertResult_1409AB3F0(const Iterator_1409AB3F0& it, bool b) : tIt(it), bInserted(b) {}
};

struct Map_1409AB3F0
{
    unsigned long long nBuckets;            // 0x00
    Node_1409AB3F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    InsertResult_1409AB3F0 Insert(const Value_1409AB3F0& rValue);
};

// Inserts a copy of the value under its key unless the key is there; a new node goes at the end of its bucket's chain.
// Returns the node's iterator (recomputed when the insert grew the table) and whether it inserted.
// 0x00000001409AB3F0
InsertResult_1409AB3F0 Map_1409AB3F0::Insert(const Value_1409AB3F0& rValue)
{
    const unsigned long long nHash = HashKey_1409AB3F0(rValue.nKey);
    if (!ppBuckets)
        sub_00000001409AB7D0_Rehash((BlzIntHashTable*)this, nBuckets);
    Node_1409AB3F0** ppSlot = &ppBuckets[nHash & (nBuckets - 1)];
    Node_1409AB3F0** ppLink = ppSlot;
    for (Node_1409AB3F0* p = *ppLink; p && rValue.nKey != p->tValue.nKey; p = p->pNext)
        ppLink = &p->pNext;
    if (Node_1409AB3F0* pFound = *ppLink)
        return InsertResult_1409AB3F0(Iterator_1409AB3F0(pFound, ppSlot, ppBuckets + nBuckets), false);
    Node_1409AB3F0* pNode = (Node_1409AB3F0*)sub_0000000140B3AC60()->Allocate(sizeof(Node_1409AB3F0), 0x10);
    pNode->pNext = nullptr;
    new (&pNode->tValue) Value_1409AB3F0(rValue);
    *ppLink = pNode;
    ++nSize;
    if (sub_00000001409AB750((Hash_14054D2D0*)this))
        ppSlot = &ppBuckets[nHash & (nBuckets - 1)];
    return InsertResult_1409AB3F0(Iterator_1409AB3F0(pNode, ppSlot, ppBuckets + nBuckets), true);
}
