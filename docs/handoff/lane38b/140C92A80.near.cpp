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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct Array_140084A20;
Array_140084A20* sub_0000000140084A20(Array_140084A20* p, const Array_140084A20* q);   // 0x0000000140084A20
// iblis: differs record type spelled by this unit

struct String_140C92A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};

struct Array_140C92A80
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Pair_140C92A80
{
    String_140C92A80 tKey;                  // 0x00
    Array_140C92A80 tValue;                 // 0x28

    Pair_140C92A80(const Pair_140C92A80& tOther)
    {
        sub_000000014005CDB0(&tKey, tOther.tKey.pData, tOther.tKey.nSize);
        sub_0000000140084A20(reinterpret_cast<Array_140084A20*>(&tValue), reinterpret_cast<const Array_140084A20*>(&tOther.tValue));
    }
};
struct Node_140C92A80
{
    Node_140C92A80* pNext;                  // 0x00
    Pair_140C92A80 tPair;                   // 0x08
};

struct Iterator_140C92A80
{
    Node_140C92A80* pNode;                  // 0x00
    Node_140C92A80** ppBucket;              // 0x08
    Node_140C92A80** ppEnd;                 // 0x10

    Iterator_140C92A80(Node_140C92A80* pNodeIn, Node_140C92A80** ppBucketIn, Node_140C92A80** ppEndIn) : pNode(pNodeIn), ppBucket(ppBucketIn), ppEnd(ppEndIn) {}
};
struct InsertResult_140C92A80
{
    Iterator_140C92A80 tIterator;           // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140C92A80(const Iterator_140C92A80& tIt, bool bIns) : tIterator(tIt), bInserted(bIns) {}
};

struct Map_140C92A80
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C92A80** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_140C92A80 Insert(const Pair_140C92A80& tValue);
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
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// 0x0000000140C92A80
InsertResult_140C92A80 Map_140C92A80::Insert(const Pair_140C92A80& tValue)
{
    const String_140C92A80& tKey = tValue.tKey;
    unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    Node_140C92A80** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140C92A80** ppLink = ppBucket;
    while (*ppLink && CompareText(tKey.pData, tKey.nSize, (*ppLink)->tPair.tKey.pData, (*ppLink)->tPair.tKey.nSize) != 0) ppLink = &(*ppLink)->pNext;
    if (*ppLink) return InsertResult_140C92A80(Iterator_140C92A80(*ppLink, ppBucket, &ppBuckets[nBucketCount]), false);
    Node_140C92A80* pNode = static_cast<Node_140C92A80*>(Allocate(sizeof(Node_140C92A80), 16));
    pNode->pNext = 0;
    ::new (&pNode->tPair) Pair_140C92A80(tValue);
    *ppLink = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount * 2);
        ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    }
    return InsertResult_140C92A80(Iterator_140C92A80(pNode, ppBucket, &ppBuckets[nBucketCount]), true);
}
