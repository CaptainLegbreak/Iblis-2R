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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs FreeType prototype; this unit spells the record types its own way
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Text_1412EAAD0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[16];                   // 0x18
};

// A network address: kind 2 is an IPv4 address with a port.
struct Address_1412EAAD0
{
    int nKind;                          // 0x00
    Text_1412EAAD0 tName;               // 0x08
    unsigned int nIPv4;                 // 0x30
    unsigned short nPort;               // 0x34
    Address_1412EAAD0(const Address_1412EAAD0& tOther)
        : nKind(tOther.nKind)
    {
        sub_000000014005CDB0(&tName, tOther.tName.pData, tOther.tName.nSize);
        nIPv4 = tOther.nIPv4;
        nPort = tOther.nPort;
    }
};

struct AddressHash_1412EAAD0
{
    unsigned long long operator()(const Address_1412EAAD0& tAddress) const;   // 0x00000001412EAAD0
};
struct Address_13463A0;
bool sub_00000001412BF540(Address_13463A0* self, Address_13463A0* other);   // 0x00000001412BF540

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x00000001412F4020

#include <new>
struct Pair_1412F3DE0
{
    Address_1412EAAD0 tKey;             // 0x00
    int nValue;                         // 0x38
    Pair_1412F3DE0(const Address_1412EAAD0& tKeyIn) : tKey(tKeyIn), nValue(0) {}
};
struct Node_1412F3DE0
{
    Node_1412F3DE0* pNext;              // 0x00
    Pair_1412F3DE0 tPair;               // 0x08
};
struct Map_1412F3DE0
{
    unsigned long long nBucketCount;    // 0x00
    Node_1412F3DE0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
    Node_1412F3DE0* Insert(Node_1412F3DE0** ppBucket, const Address_1412EAAD0& tKey);
    int& operator[](const Address_1412EAAD0& tKey);
};
inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}
inline bool IsEqual(const Address_1412EAAD0& a, const Address_1412EAAD0& b) { return sub_00000001412BF540((Address_13463A0*)&a, (Address_13463A0*)&b); }
inline Node_1412F3DE0** FindLink(Node_1412F3DE0** ppBucket, const Address_1412EAAD0& tKey)
{
    Node_1412F3DE0* pNode = *ppBucket;
    while (pNode)
    {
        if (IsEqual(tKey, pNode->tPair.tKey))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    
    return ppBucket;
}
__forceinline Node_1412F3DE0* Map_1412F3DE0::Insert(Node_1412F3DE0** ppBucket, const Address_1412EAAD0& tKey)
{
    Node_1412F3DE0* pNode = static_cast<Node_1412F3DE0*>(Allocate(sizeof(Node_1412F3DE0), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_1412F3DE0(tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount * 2);
    return pNode;
}
// 0x00000001412F3DE0
int& Map_1412F3DE0::operator[](const Address_1412EAAD0& tKey)
{
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    const AddressHash_1412EAAD0& tHash = *reinterpret_cast<const AddressHash_1412EAAD0*>(this);
    struct { unsigned long long nHash; unsigned long long nIndex; } v; v.nHash = tHash(tKey); v.nIndex = v.nHash & (nBucketCount - 1);
    Node_1412F3DE0** ppBucket = &ppBuckets[v.nIndex];
    
    Node_1412F3DE0* pFound = *FindLink(ppBucket, tKey);
    if (!pFound)
        return Insert(ppBucket, tKey)->tPair.nValue;
    return pFound->tPair.nValue;
    
}
