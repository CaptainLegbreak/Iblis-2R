// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A reference and its counts; moving it leaves the source empty.
struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
struct Element_1405BB2C0
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1405BB2C0
{
    Element_1405BB2C0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        unsigned long long nTagged;         // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };
    char aInline[10 * sizeof(Element_1405BB2C0)];   // 0x18

    Array_1405BB2C0(Array_1405BB2C0&& tOther);   // 0x00000001405BB2C0
    __forceinline ~Array_1405BB2C0()
    {
        sub_0000000140548190(reinterpret_cast<SharedPtr_140548190*>(pData), reinterpret_cast<SharedPtr_140548190*>(pData + nSize));
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};


struct Pair_140594100
{
    int nKey;                               // 0x00
    alignas(8) Array_1405BB2C0 tValue;      // 0x08
    __forceinline Pair_140594100(Pair_140594100&& t) : nKey(t.nKey), tValue(static_cast<Array_1405BB2C0&&>(t.tValue)) {}
};
struct Node_140594100
{
    Node_140594100* pNext;                  // 0x00
    Pair_140594100 tPair;                   // 0x08
    __forceinline Node_140594100(Pair_140594100&& t) : pNext(nullptr), tPair(static_cast<Pair_140594100&&>(t)) {}
};
struct BlzIntHashTable
{
    unsigned long long nBuckets;            // 0x00
    Node_140594100** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140097090
bool sub_0000000140097CE0(BlzIntHashTable* pHash);   // 0x0000000140097CE0
__forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
struct Iterator_140594100
{
    Node_140594100* pNode;                  // 0x00
    Node_140594100** ppBucket;              // 0x08
    Node_140594100** ppEnd;                 // 0x10
};
struct Result_140594100
{
    Iterator_140594100 tWhere;              // 0x00
    bool bInserted;                         // 0x18
};
// Adds an entry to the hash map keyed by an int: makes the node first, and throws it away again when the key is there.
// Gives the entry's place and whether it was added.
// 0x0000000140594100
Result_140594100* sub_0000000140594100(BlzIntHashTable* pMap, Result_140594100* pResult, Pair_140594100* pPair)
{
    if (!pMap->ppBuckets)
        sub_0000000140097090_Rehash(pMap, pMap->nBuckets);
    Node_140594100* pNew = new (sub_0000000140BB4BD0()->Alloc(sizeof(Node_140594100), 16)) Node_140594100(static_cast<Pair_140594100&&>(*pPair));
    const int nKey = pNew->tPair.nKey;
    Node_140594100** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBuckets - 1)];
    Node_140594100** ppLink = ppBucket;
    for (Node_140594100* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_140594100* pFound = *ppLink;
    if (pFound)
    {
        pNew->~Node_140594100();
        sub_0000000140BB4BD0()->Free(pNew);
        pResult->tWhere = { pFound, ppBucket, pMap->ppBuckets + pMap->nBuckets };
        pResult->bInserted = false;
        return pResult;
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++pMap->nSize;
    if (sub_0000000140097CE0(pMap))
        ppBucket = &pMap->ppBuckets[HashKey(pNew->tPair.nKey) & (pMap->nBuckets - 1)];
    pResult->tWhere = { pNew, ppBucket, pMap->ppBuckets + pMap->nBuckets };
    pResult->bInserted = true;
    return pResult;
}
