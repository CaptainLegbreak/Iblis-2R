#include <new>
// Finds the small-buffer string stored under a 64-bit key in a chained hash map (fmix64 hash), inserting an empty string
// at the head of its bucket when the key is missing; the bucket table is made on first use.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_1412CD950
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_1412CD950* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330


struct Value_1412CD950
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    Value_1412CD950()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

struct Node_1412CD950
{
    Node_1412CD950* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Value_1412CD950 tValue;             // 0x10
};

struct Map_1412CD950
{
    unsigned long long nBuckets;        // 0x00
    Node_1412CD950** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    Value_1412CD950* Get(const unsigned long long& nKey);
};

inline unsigned long long Hash_1412CD950(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x00000001412CD950
Value_1412CD950* Map_1412CD950::Get(const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
    Node_1412CD950** ppSlot = &ppBuckets[Hash_1412CD950(nKey) & (nBuckets - 1)];
    Node_1412CD950** ppLink = ppSlot;
    for (Node_1412CD950* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    Node_1412CD950* pNode = *ppLink;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
        pNode = (Node_1412CD950*)pfnAllocate(pAllocator, sizeof(Node_1412CD950), 16);
        pNode->pNext = *ppSlot;
        pNode->nKey = nKey;
        new (&pNode->tValue) Value_1412CD950;
        *ppSlot = pNode;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoad)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets * 2);
    }
    return &pNode->tValue;
}
