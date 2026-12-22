// An address-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, 0}, then grows past the load factor.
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
// iblis: differs FreeType prototype; this unit spells the record types its own way
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Text_141379330
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[16];                   // 0x18
};

// A network address: kind 2 is an IPv4 address with a port.
struct Address_141379330
{
    int nKind;                          // 0x00
    Text_141379330 tName;               // 0x08
    unsigned int nIPv4;                 // 0x30
    unsigned short nPort;               // 0x34
    Address_141379330(const Address_141379330& tOther)
        : nKind(tOther.nKind)
    {
        sub_000000014005CDA0(&tName, tOther.tName.pData, tOther.tName.nSize);
        nIPv4 = tOther.nIPv4;
        nPort = tOther.nPort;
    }
};

struct AddressHash_141379330
{
    unsigned long long operator()(const Address_141379330& tAddress) const;   // 0x0000000141379330
};
struct Address_13463A0;
bool sub_0000000141346230(Address_13463A0* self, Address_13463A0* other);   // 0x0000000141346230

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000141382870

#include <new>
struct Pair_141382630
{
    Address_141379330 tKey;             // 0x00
    int nValue;                         // 0x38
    Pair_141382630(const Address_141379330& tKeyIn) : tKey(tKeyIn), nValue(0) {}
};
struct Node_141382630
{
    Node_141382630* pNext;              // 0x00
    Pair_141382630 tPair;               // 0x08
};
struct Map_141382630
{
    unsigned long long nBucketCount;    // 0x00
    Node_141382630** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
    Node_141382630* Insert(Node_141382630** ppBucket, const Address_141379330& tKey);
    int& operator[](const Address_141379330& tKey);
};
inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}
inline bool IsEqual(const Address_141379330& a, const Address_141379330& b) { return sub_0000000141346230((Address_13463A0*)&a, (Address_13463A0*)&b); }
inline Node_141382630** FindLink(Node_141382630** ppBucket, const Address_141379330& tKey)
{
    Node_141382630* pNode = *ppBucket;
    while (pNode)
    {
        if (IsEqual(tKey, pNode->tPair.tKey))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    
    return ppBucket;
}
__forceinline Node_141382630* Map_141382630::Insert(Node_141382630** ppBucket, const Address_141379330& tKey)
{
    Node_141382630* pNode = static_cast<Node_141382630*>(Allocate(sizeof(Node_141382630), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_141382630(tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
    return pNode;
}
// 0x0000000141382630
int& Map_141382630::operator[](const Address_141379330& tKey)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    const AddressHash_141379330& tHash = *reinterpret_cast<const AddressHash_141379330*>(this);
    struct { unsigned long long nHash; unsigned long long nIndex; } v; v.nHash = tHash(tKey); v.nIndex = v.nHash & (nBucketCount - 1);
    Node_141382630** ppBucket = &ppBuckets[v.nIndex];
    
    Node_141382630* pFound = *FindLink(ppBucket, tKey);
    if (!pFound)
        return Insert(ppBucket, tKey)->tPair.nValue;
    return pFound->tPair.nValue;
    
}
