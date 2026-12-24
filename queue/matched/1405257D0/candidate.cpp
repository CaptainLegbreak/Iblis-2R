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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A reference and its counts; moving it leaves the source empty.
struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
struct Element_14054C7F0
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14054C7F0
{
    Element_14054C7F0* pData;           // 0x00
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
    char aInline[10 * sizeof(Element_14054C7F0)];   // 0x18

    Array_14054C7F0(Array_14054C7F0&& tOther);   // 0x000000014054C7F0
    __forceinline ~Array_14054C7F0()
    {
        sub_00000001404D9940(reinterpret_cast<SharedPtr_1404D9940*>(pData), reinterpret_cast<SharedPtr_1404D9940*>(pData + nSize));
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};


struct Pair_1405257D0
{
    int nKey;                               // 0x00
    alignas(8) Array_14054C7F0 tValue;      // 0x08
    __forceinline Pair_1405257D0(Pair_1405257D0&& t) : nKey(t.nKey), tValue(static_cast<Array_14054C7F0&&>(t.tValue)) {}
};
struct Node_1405257D0
{
    Node_1405257D0* pNext;                  // 0x00
    Pair_1405257D0 tPair;                   // 0x08
    __forceinline Node_1405257D0(Pair_1405257D0&& t) : pNext(nullptr), tPair(static_cast<Pair_1405257D0&&>(t)) {}
};
struct BlzIntHashTable
{
    unsigned long long nBuckets;            // 0x00
    Node_1405257D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40
bool sub_0000000140087690(BlzIntHashTable* pHash);   // 0x0000000140087690
__forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
struct Iterator_1405257D0
{
    Node_1405257D0* pNode;                  // 0x00
    Node_1405257D0** ppBucket;              // 0x08
    Node_1405257D0** ppEnd;                 // 0x10
};
struct Result_1405257D0
{
    Iterator_1405257D0 tWhere;              // 0x00
    bool bInserted;                         // 0x18
};
// Adds an entry to the hash map keyed by an int: makes the node first, and throws it away again when the key is there.
// Gives the entry's place and whether it was added.
// 0x00000001405257D0
Result_1405257D0* sub_00000001405257D0(BlzIntHashTable* pMap, Result_1405257D0* pResult, Pair_1405257D0* pPair)
{
    if (!pMap->ppBuckets)
        sub_0000000140086A40_Rehash(pMap, pMap->nBuckets);
    Node_1405257D0* pNew = new (sub_0000000140B3AC60()->Alloc(sizeof(Node_1405257D0), 16)) Node_1405257D0(static_cast<Pair_1405257D0&&>(*pPair));
    const int nKey = pNew->tPair.nKey;
    Node_1405257D0** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBuckets - 1)];
    Node_1405257D0** ppLink = ppBucket;
    for (Node_1405257D0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_1405257D0* pFound = *ppLink;
    if (pFound)
    {
        pNew->~Node_1405257D0();
        sub_0000000140B3AC60()->Free(pNew);
        pResult->tWhere = { pFound, ppBucket, pMap->ppBuckets + pMap->nBuckets };
        pResult->bInserted = false;
        return pResult;
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++pMap->nSize;
    if (sub_0000000140087690(pMap))
        ppBucket = &pMap->ppBuckets[HashKey(pNew->tPair.nKey) & (pMap->nBuckets - 1)];
    pResult->tWhere = { pNew, ppBucket, pMap->ppBuckets + pMap->nBuckets };
    pResult->bInserted = true;
    return pResult;
}
