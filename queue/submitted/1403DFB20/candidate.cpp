#include <new>
// Finds the 8-byte value stored under a 64-bit key in a chained hash map (fmix64 hash), inserting a zeroed value
// at the head of its bucket when the key is missing; the bucket table is made on first use.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_1403DFB20
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_1403DFB20* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220


struct Value_1403DFB20
{
    int nA;
    int nB = 0;
};

struct Node_1403DFB20
{
    Node_1403DFB20* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Value_1403DFB20 tValue;             // 0x10
};

struct Map_1403DFB20
{
    unsigned long long nBuckets;        // 0x00
    Node_1403DFB20** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    Value_1403DFB20* Get(const unsigned long long& nKey);
};

inline unsigned long long Hash_1403DFB20(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x00000001403DFB20
Value_1403DFB20* Map_1403DFB20::Get(const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBuckets);
    Node_1403DFB20** ppSlot = &ppBuckets[Hash_1403DFB20(nKey) & (nBuckets - 1)];
    Node_1403DFB20** ppLink = ppSlot;
    for (Node_1403DFB20* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    Node_1403DFB20* pNode = *ppLink;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
        pNode = (Node_1403DFB20*)pfnAllocate(pAllocator, sizeof(Node_1403DFB20), 16);
        pNode->pNext = *ppSlot;
        pNode->nKey = nKey;
        new (&pNode->tValue) Value_1403DFB20();
        *ppSlot = pNode;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoad)
            sub_00000001400F9220((sub_000000014098D230_Object*)this, nBuckets * 2);
    }
    return &pNode->tValue;
}
