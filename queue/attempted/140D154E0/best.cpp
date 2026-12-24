// A string-keyed hash map's insert(const value_type&): finds the key's link; when missing, allocates a node
// {next, key, copied array}, links it in and grows past the load factor. Returns {iterator, inserted}.
#include <cstring>
#include <new>

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct Array_140095460;
Array_140095460* sub_0000000140095460(Array_140095460* p, const Array_140095460* q);   // 0x0000000140095460
// iblis: differs record type spelled by this unit

struct String_140D154E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};

struct Array_140D154E0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Pair_140D154E0
{
    String_140D154E0 tKey;                  // 0x00
    Array_140D154E0 tValue;                 // 0x28

    Pair_140D154E0(const Pair_140D154E0& tOther)
    {
        sub_000000014005CDA0(&tKey, tOther.tKey.pData, tOther.tKey.nSize);
        sub_0000000140095460(reinterpret_cast<Array_140095460*>(&tValue), reinterpret_cast<const Array_140095460*>(&tOther.tValue));
    }
};
struct Node_140D154E0
{
    Node_140D154E0* pNext;                  // 0x00
    Pair_140D154E0 tPair;                   // 0x08
};

struct Iterator_140D154E0
{
    Node_140D154E0* pNode;                  // 0x00
    Node_140D154E0** ppBucket;              // 0x08
    Node_140D154E0** ppEnd;                 // 0x10

    Iterator_140D154E0(Node_140D154E0* pNodeIn, Node_140D154E0** ppBucketIn, Node_140D154E0** ppEndIn) : pNode(pNodeIn), ppBucket(ppBucketIn), ppEnd(ppEndIn) {}
};
struct InsertResult_140D154E0
{
    Iterator_140D154E0 tIterator;           // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140D154E0(const Iterator_140D154E0& tIt, bool bIns) : tIterator(tIt), bInserted(bIns) {}
};

struct Map_140D154E0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140D154E0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_140D154E0 Insert(const Pair_140D154E0& tValue);
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft <= nRight ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// 0x0000000140D154E0
InsertResult_140D154E0 Map_140D154E0::Insert(const Pair_140D154E0& tValue)
{
    const String_140D154E0& tKey = tValue.tKey;
    unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    Node_140D154E0** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140D154E0** ppLink = ppBucket;
    while (*ppLink && CompareText(tKey.pData, tKey.nSize, (*ppLink)->tPair.tKey.pData, (*ppLink)->tPair.tKey.nSize) != 0) ppLink = &(*ppLink)->pNext;
    if (*ppLink) return InsertResult_140D154E0(Iterator_140D154E0(*ppLink, ppBucket, &ppBuckets[nBucketCount]), false);
    Node_140D154E0* pNode = static_cast<Node_140D154E0*>(Allocate(sizeof(Node_140D154E0), 16));
    pNode->pNext = 0;
    ::new (&pNode->tPair) Pair_140D154E0(tValue);
    *ppLink = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
        ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    }
    return InsertResult_140D154E0(Iterator_140D154E0(pNode, ppBucket, &ppBuckets[nBucketCount]), true);
}
