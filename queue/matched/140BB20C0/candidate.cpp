// 0x0000000140BB20C0: string-keyed hash map operator[]: allocates the buckets on first use, finds the key's link
// (0x140064A60), and when missing inserts a node {next, key, empty inner map}, then grows past the load factor.
typedef unsigned long long uint64_t;
struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs FreeType prototype; this unit spells the record types its own way

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way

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

struct String_140BB20C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Inner_140BB20C0
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct Node_140BB20C0
{
    Node_140BB20C0* pNext;                  // 0x00
    String_140BB20C0 tKey;                  // 0x08
    Inner_140BB20C0 tValue;                // 0x30
};

struct Map_140BB20C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140BB20C0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x0000000140BB20C0
Inner_140BB20C0* sub_0000000140BB20C0(Map_140BB20C0* pMap, const String_140C2E2D0* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(pMap), pMap->nBucketCount);
    Node_140BB20C0** ppBuckets = pMap->ppBuckets;
    Node_140BB20C0** ppBucket = &ppBuckets[sub_000000014005F960(pKey->pData, pKey->nSize) & (pMap->nBucketCount - 1)];
    Node_140BB20C0** ppLink = reinterpret_cast<Node_140BB20C0**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), pKey));
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_140BB20C0* pNode = static_cast<Node_140BB20C0*>(pfAlloc(pAllocator, sizeof(Node_140BB20C0), 16));
        pNode->pNext = *ppBucket;
        sub_000000014005CDB0(&pNode->tKey, pKey->pData, pKey->nSize);
        pNode->tValue.nBucketCount = 8;
        pNode->tValue.nSize = 0;
        pNode->tValue.ppBuckets = 0;
        pNode->tValue.fMaxLoadFactor = 1.0f;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_0000000140077410(reinterpret_cast<Set_140077F70*>(pMap));
        return &pNode->tValue;
    }
    return &(*ppLink)->tValue;
}
