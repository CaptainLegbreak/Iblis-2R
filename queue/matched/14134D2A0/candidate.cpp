#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long Size;

struct Node_14134D2A0
{
    Node_14134D2A0* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
};

struct Owner_14134D2A0
{
    unsigned char pad000[0xE8];
    Size nBuckets;                  // 0xE8
    Node_14134D2A0** ppBuckets;     // 0xF0
    Size nCount;                    // 0xF8
};

static inline Size Hash_14134D2A0(unsigned long long nKey)
{
    Size h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline Node_14134D2A0** Locate_14134D2A0(Node_14134D2A0** ppLink, unsigned long long nKey)
{
    Node_14134D2A0* pNode = *ppLink;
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
// 0x000000014134D2A0
void sub_000000014134D2A0(Owner_14134D2A0* pThis, unsigned long long nKey)
{
    if (!pThis->ppBuckets)
        return;
    Node_14134D2A0** ppLink = Locate_14134D2A0(&pThis->ppBuckets[Hash_14134D2A0(nKey) & (pThis->nBuckets - 1)], nKey);
    Node_14134D2A0* pNode = *ppLink;
    if (pNode)
    {
        Node_14134D2A0* pNext = pNode->pNext;
        sub_0000000140BB4BD0()->Free(pNode);
        *ppLink = pNext;
        --pThis->nCount;
    }
}
