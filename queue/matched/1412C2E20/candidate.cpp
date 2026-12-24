#include <new>
// Finds the value stored under a 64-bit key in a chained hash map (fmix64 hash), inserting a new one
// at the head of its bucket when the key is missing; the bucket table is made on first use.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_1412C2E20
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_1412C2E20* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct U64HashTable_1412C3560;
void sub_00000001412C3560(U64HashTable_1412C3560* pObject, unsigned long long nValue);   // 0x00000001412C3560


struct __declspec(align(16)) Value_1412C2E20
{
    char aData[0xA0];

    Value_1412C2E20();   // 0x00000001412BFDD0
};

struct Node_1412C2E20
{
    Node_1412C2E20* pNext;              // 0x00
    char unk0x08[8];
    unsigned long long nKey;            // 0x10
    Value_1412C2E20 tValue;             // 0x20
};

struct Map_1412C2E20
{
    unsigned long long nBuckets;        // 0x00
    Node_1412C2E20** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    Value_1412C2E20* Get(const unsigned long long& nKey);
};

inline unsigned long long Hash_1412C2E20(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x00000001412C2E20
Value_1412C2E20* Map_1412C2E20::Get(const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_00000001412C3560((U64HashTable_1412C3560*)this, nBuckets);
    Node_1412C2E20** ppSlot = &ppBuckets[Hash_1412C2E20(nKey) & (nBuckets - 1)];
    Node_1412C2E20** ppLink = ppSlot;
    for (Node_1412C2E20* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    Node_1412C2E20* pNode = *ppLink;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
        pNode = (Node_1412C2E20*)pfnAllocate(pAllocator, sizeof(Node_1412C2E20), 16);
        pNode->pNext = *ppSlot;
        pNode->nKey = nKey;
        new (&pNode->tValue) Value_1412C2E20();
        *ppSlot = pNode;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoad)
            sub_00000001412C3560((U64HashTable_1412C3560*)this, nBuckets * 2);
    }
    return &pNode->tValue;
}
