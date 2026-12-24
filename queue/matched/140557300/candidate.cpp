struct IAllocator_415AEB00;
struct IAllocatorVtbl_140557300
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_140557300* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

struct Hash_14050FFD0;
bool sub_000000014050FFD0(Hash_14050FFD0* pHash);   // 0x000000014050FFD0


struct Node_140557300
{
    Node_140557300* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    int nValue;                         // 0x10
};

inline unsigned long long Hash_140557300(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

struct Map_140557300
{
    unsigned long long nBuckets;        // 0x00
    Node_140557300** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    int& operator[](const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
        Node_140557300** ppSlot = &ppBuckets[Hash_140557300(nKey) & (nBuckets - 1)];
        Node_140557300** ppLink = ppSlot;
        for (Node_140557300* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_140557300* pNode = *ppLink;
        if (!pNode)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
            pNode = (Node_140557300*)pfnAllocate(pAllocator, sizeof(Node_140557300), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            pNode->nValue = 0;
            *ppSlot = pNode;
            ++nSize;
            sub_000000014050FFD0((Hash_14050FFD0*)this);
            return pNode->nValue;
        }
        return pNode->nValue;
    }
};


struct Registry_140557300
{
    char pad0x000[0xFB0];
    Map_140557300 tValues;              // 0xFB0
};

struct Binding_140557300
{
    char pad0x00[0x08];
    unsigned long long nKey;            // 0x08
    Registry_140557300* pRegistry;      // 0x10

    void sub_0000000140557300(const int* pValue);
};

// Stores the value under this binding's key in the registry's map.
// 0x0000000140557300
void Binding_140557300::sub_0000000140557300(const int* pValue)
{
    int nValue = *pValue;
    pRegistry->tValues[nKey] = nValue;
}
