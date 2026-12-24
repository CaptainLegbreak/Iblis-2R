// A string-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link (0x140064A60), and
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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs FreeType prototype; this unit spells the record types its own way

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct Hash_14054D2D0;
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Value_141319560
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

struct Node_141319560
{
    Node_141319560* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08 (the key string)
    Value_141319560 tValue;                 // 0x30
};

struct Map_141319560
{
    unsigned long long nBucketCount;        // 0x00
    Node_141319560** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000141319560
Value_141319560* sub_0000000141319560(Map_141319560* pMap, const String_140C2E2D0* pKey)
{
    Node_141319560** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_141319560** ppBucket = &ppBuckets[sub_000000014005F960(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_141319560* pFound = *reinterpret_cast<Node_141319560**>(sub_0000000140064A60((unsigned long long)pMap, reinterpret_cast<Node_140C2E2D0**>(ppBucket), pKey));
    if (!pFound)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_141319560* pNode = static_cast<Node_141319560*>(pfAlloc(pAllocator, sizeof(Node_141319560), 16));
        pNode->pNext = *ppBucket;
        sub_000000014005CDB0(pNode->aKey, pKey->pData, pKey->nSize);
        new (&pNode->tValue) Value_141319560();
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140077410((Set_140077F70*)(reinterpret_cast<Hash_14054D2D0*>(pMap)));
        return &pNode->tValue;
    }
    return &pFound->tValue;
}
