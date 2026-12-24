#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef unsigned long long Size;

struct Node_1412C5E20
{
    Node_1412C5E20* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
};

struct Owner_1412C5E20
{
    unsigned char pad000[0xE8];
    Size nBuckets;                  // 0xE8
    Node_1412C5E20** ppBuckets;     // 0xF0
    Size nCount;                    // 0xF8
};

static inline Size Hash_1412C5E20(unsigned long long nKey)
{
    Size h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline Node_1412C5E20** Locate_1412C5E20(Node_1412C5E20** ppLink, unsigned long long nKey)
{
    Node_1412C5E20* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}

// Removes the entry with the key from the owner's hash set at +0xE8, if present.
// 0x00000001412C5E20
void sub_00000001412C5E20(Owner_1412C5E20* pThis, unsigned long long nKey)
{
    if (!pThis->ppBuckets)
        return;
    Node_1412C5E20** ppLink = Locate_1412C5E20(&pThis->ppBuckets[Hash_1412C5E20(nKey) & (pThis->nBuckets - 1)], nKey);
    Node_1412C5E20* pNode = *ppLink;
    if (pNode)
    {
        Node_1412C5E20* pNext = pNode->pNext;
        sub_0000000140B3AC60()->Free(pNode);
        *ppLink = pNext;
        --pThis->nCount;
    }
}
