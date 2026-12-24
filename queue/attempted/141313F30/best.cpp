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
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

// A network address, the map's key: its kind, its text, its IPv4 address and port.
struct Address_13463A0
{
    unsigned int nKind;                         // 0x00
    String_000000014005D040 tName;              // 0x08
    unsigned int nIPv4;                         // 0x30
    unsigned short nPort;                       // 0x34
};
bool sub_00000001412BF540(Address_13463A0* self, Address_13463A0* other);   // 0x00000001412BF540

struct Key_1412EAAD0;
struct KeyHash_1412EAAD0
{
    unsigned long long operator()(const Key_1412EAAD0& tKey) const;   // 0x00000001412EAAD0
};

struct Object_141310780
{
    char a[0x58];
    Object_141310780();   // 0x0000000141310780
};

struct Node_141313F30
{
    Node_141313F30* pNext;                  // 0x00
    unsigned int nKind;                     // 0x08
    char pad0C[4];
    String_000000014005D040 tName;          // 0x10
    unsigned int nIPv4;                     // 0x38
    unsigned short nPort;                   // 0x3C
    char pad3E[2];
    Object_141310780 tValue;                // 0x40
};

struct Hash_14054D2D0;
bool sub_0000000141314100(Hash_14054D2D0* pHash);   // 0x0000000141314100

struct Map_141313F30;
void sub_00000001412F4020(Map_141313F30* pMap, unsigned long long nRequested);   // 0x00000001412F4020
// iblis: differs the rehash shared by the address-keyed tables

// An address-keyed chained hash map.
struct Map_141313F30
{
    unsigned long long nBucketCount;        // 0x00
    Node_141313F30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Object_141310780& sub_0000000141313F30(Address_13463A0&& tKey);
};

// operator[]: finds the address's value, or inserts the address with a new value at the head of its bucket.
// 0x0000000141313F30
Object_141310780& Map_141313F30::sub_0000000141313F30(Address_13463A0&& tKey)
{
    if (!ppBuckets)
        sub_00000001412F4020(this, nBucketCount);
    unsigned long long nHash = KeyHash_1412EAAD0()(reinterpret_cast<const Key_1412EAAD0&>(tKey));
    Node_141313F30** ppBucket = &ppBuckets[(nBucketCount - 1) & nHash];
    Node_141313F30** ppLink = ppBucket;
    for (Node_141313F30* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (sub_00000001412BF540(&tKey, (Address_13463A0*)&pNode->nKind))
            break;
        ppLink = &pNode->pNext;
    }
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        Node_141313F30* pNode = (Node_141313F30*)pfAlloc(pAllocator, 0x98, 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKind = tKey.nKind;
        pNode->tName.String_000000014005D040::String_000000014005D040(static_cast<String_000000014005D040&&>(tKey.tName));
        pNode->nIPv4 = tKey.nIPv4;
        pNode->nPort = tKey.nPort;
        pNode->tValue.Object_141310780::Object_141310780();
        *ppBucket = pNode;
        ++nSize;
        sub_0000000141314100((Hash_14054D2D0*)this);
        return pNode->tValue;
    }
    return (*ppLink)->tValue;
}
