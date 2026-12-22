#include <new>
// Finds the value stored under a 64-bit key in a chained hash map (fmix64 hash), inserting a new one
// at the head of its bucket when the key is missing; the bucket table is made on first use.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_141349C00
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_141349C00* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct U64HashTable_14134A340;
void sub_000000014134A340(U64HashTable_14134A340* pObject, unsigned long long nValue);   // 0x000000014134A340


struct __declspec(align(16)) Value_141349C00
{
    char aData[0xA0];

    Value_141349C00();   // 0x0000000141346AC0
};

struct Node_141349C00
{
    Node_141349C00* pNext;              // 0x00
    char unk0x08[8];
    unsigned long long nKey;            // 0x10
    Value_141349C00 tValue;             // 0x20
};

struct Map_141349C00
{
    unsigned long long nBuckets;        // 0x00
    Node_141349C00** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    Value_141349C00* Get(const unsigned long long& nKey);
};

inline unsigned long long Hash_141349C00(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x0000000141349C00
Value_141349C00* Map_141349C00::Get(const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_000000014134A340((U64HashTable_14134A340*)this, nBuckets);
    Node_141349C00** ppSlot = &ppBuckets[Hash_141349C00(nKey) & (nBuckets - 1)];
    Node_141349C00** ppLink = ppSlot;
    for (Node_141349C00* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    Node_141349C00* pNode = *ppLink;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
        pNode = (Node_141349C00*)pfnAllocate(pAllocator, sizeof(Node_141349C00), 16);
        pNode->pNext = *ppSlot;
        pNode->nKey = nKey;
        new (&pNode->tValue) Value_141349C00();
        *ppSlot = pNode;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoad)
            sub_000000014134A340((U64HashTable_14134A340*)this, nBuckets * 2);
    }
    return &pNode->tValue;
}
