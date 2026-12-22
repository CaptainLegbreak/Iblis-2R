#include <new>
// Finds the small-buffer string stored under a 64-bit key in a chained hash map (fmix64 hash), inserting an empty string
// at the head of its bucket when the key is missing; the bucket table is made on first use.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_141358BF0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_141358BF0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220


struct Value_141358BF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    Value_141358BF0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

struct Node_141358BF0
{
    Node_141358BF0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Value_141358BF0 tValue;             // 0x10
};

struct Map_141358BF0
{
    unsigned long long nBuckets;        // 0x00
    Node_141358BF0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    Value_141358BF0* Get(const unsigned long long& nKey);
};

inline unsigned long long Hash_141358BF0(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x0000000141358BF0
Value_141358BF0* Map_141358BF0::Get(const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBuckets);
    Node_141358BF0** ppSlot = &ppBuckets[Hash_141358BF0(nKey) & (nBuckets - 1)];
    Node_141358BF0** ppLink = ppSlot;
    for (Node_141358BF0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    Node_141358BF0* pNode = *ppLink;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
        pNode = (Node_141358BF0*)pfnAllocate(pAllocator, sizeof(Node_141358BF0), 16);
        pNode->pNext = *ppSlot;
        pNode->nKey = nKey;
        new (&pNode->tValue) Value_141358BF0;
        *ppSlot = pNode;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoad)
            sub_00000001400F9220((sub_000000014098D230_Object*)this, nBuckets * 2);
    }
    return &pNode->tValue;
}
