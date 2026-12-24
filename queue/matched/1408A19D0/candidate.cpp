// A string-keyed hash map's operator[] for a 16-byte value: allocates the buckets on first use, finds the key's link
// (0x140064A60), and when missing inserts a node {next, key string built from the view, zeroed value}, then grows
// past the load factor.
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

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct String_1404883D0;
struct StringView_1404883D0;
String_1404883D0* sub_00000001404883D0(String_1404883D0* pString, const StringView_1404883D0* pSource);   // 0x00000001404883D0

struct Value_1408A19D0
{
    unsigned long long n0;
    unsigned long long n8;
};

struct Node_1408A19D0
{
    Node_1408A19D0* pNext;                  // 0x00
    char aKey[0x98];                        // 0x08 (a string with a large inline buffer)
    Value_1408A19D0 tValue;                 // 0xA0
};

struct Map_1408A19D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1408A19D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x00000001408A19D0
Value_1408A19D0* sub_00000001408A19D0(Map_1408A19D0* pMap, const String_140C2E2D0* pKey)
{
    Node_1408A19D0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_1408A19D0** ppBucket = &ppBuckets[sub_000000014005F960(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_1408A19D0* pFound = *reinterpret_cast<Node_1408A19D0**>(sub_0000000140064A60((unsigned long long)pMap, reinterpret_cast<Node_140C2E2D0**>(ppBucket), pKey));
    if (!pFound)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_1408A19D0* pNode = static_cast<Node_1408A19D0*>(pfAlloc(pAllocator, sizeof(Node_1408A19D0), 16));
        pNode->pNext = *ppBucket;
        sub_00000001404883D0(reinterpret_cast<String_1404883D0*>(pNode->aKey), reinterpret_cast<const StringView_1404883D0*>(pKey));
        pNode->tValue.n0 = 0;
        pNode->tValue.n8 = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140077410(reinterpret_cast<Set_140077F70*>(pMap));
        return &pNode->tValue;
    }
    return &pFound->tValue;
}
