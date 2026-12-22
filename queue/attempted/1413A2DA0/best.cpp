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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

// A network address, the map's key: its kind, its text, its IPv4 address and port.
struct Address_13463A0
{
    unsigned int nKind;                         // 0x00
    String_000000014005D060 tName;              // 0x08
    unsigned int nIPv4;                         // 0x30
    unsigned short nPort;                       // 0x34
};
bool sub_0000000141346230(Address_13463A0* self, Address_13463A0* other);   // 0x0000000141346230

struct Key_141379330;
struct KeyHash_141379330
{
    unsigned long long operator()(const Key_141379330& tKey) const;   // 0x0000000141379330
};

struct Object_14139F5E0
{
    char a[0x58];
    Object_14139F5E0();   // 0x000000014139F5E0
};

struct Node_1413A2DA0
{
    Node_1413A2DA0* pNext;                  // 0x00
    unsigned int nKind;                     // 0x08
    char pad0C[4];
    String_000000014005D060 tName;          // 0x10
    unsigned int nIPv4;                     // 0x38
    unsigned short nPort;                   // 0x3C
    char pad3E[2];
    Object_14139F5E0 tValue;                // 0x40
};

struct Hash_1405BBDA0;
bool sub_00000001413A2F70(Hash_1405BBDA0* pHash);   // 0x00000001413A2F70

struct Map_1413A2DA0;
void sub_0000000141382870(Map_1413A2DA0* pMap, unsigned long long nRequested);   // 0x0000000141382870
// iblis: differs the rehash shared by the address-keyed tables

// An address-keyed chained hash map.
struct Map_1413A2DA0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A2DA0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Object_14139F5E0& sub_00000001413A2DA0(Address_13463A0&& tKey);
};

// operator[]: finds the address's value, or inserts the address with a new value at the head of its bucket.
// 0x00000001413A2DA0
Object_14139F5E0& Map_1413A2DA0::sub_00000001413A2DA0(Address_13463A0&& tKey)
{
    if (!ppBuckets)
        sub_0000000141382870(this, nBucketCount);
    unsigned long long nHash = KeyHash_141379330()(reinterpret_cast<const Key_141379330&>(tKey));
    Node_1413A2DA0** ppBucket = &ppBuckets[(nBucketCount - 1) & nHash];
    Node_1413A2DA0** ppLink = ppBucket;
    for (Node_1413A2DA0* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (sub_0000000141346230(&tKey, (Address_13463A0*)&pNode->nKind))
            break;
        ppLink = &pNode->pNext;
    }
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        Node_1413A2DA0* pNode = (Node_1413A2DA0*)pfAlloc(pAllocator, 0x98, 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKind = tKey.nKind;
        pNode->tName.String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(tKey.tName));
        pNode->nIPv4 = tKey.nIPv4;
        pNode->nPort = tKey.nPort;
        pNode->tValue.Object_14139F5E0::Object_14139F5E0();
        *ppBucket = pNode;
        ++nSize;
        sub_00000001413A2F70((Hash_1405BBDA0*)this);
        return pNode->tValue;
    }
    return (*ppLink)->tValue;
}
