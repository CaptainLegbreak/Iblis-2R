struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long Size;

struct Node_141394690
{
    Node_141394690* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
};

struct Owner_141394690
{
    unsigned char pad000[0x138];
    Size nBuckets;                  // 0x138
    Node_141394690** ppBuckets;     // 0x140
    Size nCount;                    // 0x148
};

static inline Size Hash_141394690(unsigned long long nKey)
{
    Size h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline Node_141394690** Locate_141394690(Node_141394690** ppLink, unsigned long long nKey)
{
    Node_141394690* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}

// Removes the entry with the key from the owner's hash set at +0x138, if present.
// 0x0000000141394690
void sub_0000000141394690(Owner_141394690* pThis, unsigned long long nKey)
{
    if (!pThis->ppBuckets)
        return;
    Node_141394690** ppLink = Locate_141394690(&pThis->ppBuckets[Hash_141394690(nKey) & (pThis->nBuckets - 1)], nKey);
    Node_141394690* pNode = *ppLink;
    if (pNode)
    {
        Node_141394690* pNext = pNode->pNext;
        sub_0000000140BB4BD0()->Free(pNode);
        *ppLink = pNext;
        --pThis->nCount;
    }
}
