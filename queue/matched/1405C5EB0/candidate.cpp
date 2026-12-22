struct IAllocator_415AEB00;
struct IAllocatorVtbl_1405C5EB0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_1405C5EB0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Hash_14057E9E0;
bool sub_000000014057E9E0(Hash_14057E9E0* pHash);   // 0x000000014057E9E0


struct Node_1405C5EB0
{
    Node_1405C5EB0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    int nValue;                         // 0x10
};

inline unsigned long long Hash_1405C5EB0(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

struct Map_1405C5EB0
{
    unsigned long long nBuckets;        // 0x00
    Node_1405C5EB0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    int& operator[](const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets);
        Node_1405C5EB0** ppSlot = &ppBuckets[Hash_1405C5EB0(nKey) & (nBuckets - 1)];
        Node_1405C5EB0** ppLink = ppSlot;
        for (Node_1405C5EB0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_1405C5EB0* pNode = *ppLink;
        if (!pNode)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
            pNode = (Node_1405C5EB0*)pfnAllocate(pAllocator, sizeof(Node_1405C5EB0), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            pNode->nValue = 0;
            *ppSlot = pNode;
            ++nSize;
            sub_000000014057E9E0((Hash_14057E9E0*)this);
            return pNode->nValue;
        }
        return pNode->nValue;
    }
};


struct Registry_1405C5EB0
{
    char pad0x000[0xFB0];
    Map_1405C5EB0 tValues;              // 0xFB0
};

struct Binding_1405C5EB0
{
    char pad0x00[0x08];
    unsigned long long nKey;            // 0x08
    Registry_1405C5EB0* pRegistry;      // 0x10

    void sub_00000001405C5EB0(const int* pValue);
};

// Stores the value under this binding's key in the registry's map.
// 0x00000001405C5EB0
void Binding_1405C5EB0::sub_00000001405C5EB0(const int* pValue)
{
    int nValue = *pValue;
    pRegistry->tValues[nKey] = nValue;
}
