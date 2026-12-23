// A string-keyed hash map's operator[] for a 16-byte value: allocates the buckets on first use, finds the key's link
// (0x140069FB0), and when missing inserts a node {next, key string built from the view, zeroed value}, then grows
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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Hash_1405BBDA0* pHash);   // 0x0000000140086120

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_1404D4AF0;
struct StringView_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0* pString, const StringView_1404D4AF0* pSource);   // 0x00000001404D4AF0

struct Value_140912FF0
{
    unsigned long long n0;
    unsigned long long n8;
};

struct Node_140912FF0
{
    Node_140912FF0* pNext;                  // 0x00
    char aKey[0x98];                        // 0x08 (a string with a large inline buffer)
    Value_140912FF0 tValue;                 // 0xA0
};

struct Map_140912FF0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140912FF0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000140912FF0
Value_140912FF0* sub_0000000140912FF0(Map_140912FF0* pMap, const String_140CA9E50* pKey)
{
    Node_140912FF0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_140912FF0** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_140912FF0* pFound = *reinterpret_cast<Node_140912FF0**>(sub_0000000140069FB0((unsigned long long)pMap, reinterpret_cast<Node_140CA9E50**>(ppBucket), pKey));
    if (!pFound)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_140912FF0* pNode = static_cast<Node_140912FF0*>(pfAlloc(pAllocator, sizeof(Node_140912FF0), 16));
        pNode->pNext = *ppBucket;
        sub_00000001404D4AF0(reinterpret_cast<String_1404D4AF0*>(pNode->aKey), reinterpret_cast<const StringView_1404D4AF0*>(pKey));
        pNode->tValue.n0 = 0;
        pNode->tValue.n8 = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140086120(reinterpret_cast<Hash_1405BBDA0*>(pMap));
        return &pNode->tValue;
    }
    return &pFound->tValue;
}
