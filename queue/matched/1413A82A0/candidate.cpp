// A string-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link (0x140069FB0), and
// when missing inserts a node {next, key string, value-initialised record}, then grows past the load factor.
#include <new>
typedef unsigned long long uint64_t;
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

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct Hash_1405BBDA0;
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140095600(Set_140086D30* pHash);   // 0x0000000140095600

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Value_1413A82A0
{
    void* p00 = nullptr;
    void* p08 = nullptr;
    void* p10 = nullptr;
    void* p18 = nullptr;
    void* p20 = nullptr;
    void* p28 = nullptr;
    void* p30 = nullptr;
    void* p38 = nullptr;
    void* p40 = nullptr;
    void* p48 = nullptr;
    bool b50 = false;
};

struct Node_1413A82A0
{
    Node_1413A82A0* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08 (the key string)
    Value_1413A82A0 tValue;                 // 0x30
};

struct Map_1413A82A0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A82A0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x00000001413A82A0
Value_1413A82A0* sub_00000001413A82A0(Map_1413A82A0* pMap, const String_140CA9E50* pKey)
{
    Node_1413A82A0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_1413A82A0** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_1413A82A0* pFound = *reinterpret_cast<Node_1413A82A0**>(sub_0000000140069FB0((unsigned long long)pMap, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    if (!pFound)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_1413A82A0* pNode = static_cast<Node_1413A82A0*>(pfAlloc(pAllocator, sizeof(Node_1413A82A0), 16));
        pNode->pNext = *ppBucket;
        sub_000000014005CDA0(pNode->aKey, pKey->pData, pKey->nSize);
        new (&pNode->tValue) Value_1413A82A0();
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140095600((Set_140086D30*)(reinterpret_cast<Hash_1405BBDA0*>(pMap)));
        return &pNode->tValue;
    }
    return &pFound->tValue;
}
