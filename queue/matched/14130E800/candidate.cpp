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

// A string that owns its buffer unless its capacity is negative.
struct String_14130E800
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_14130E800()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Node_14130E800
{
    Node_14130E800* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    String_14130E800 sValue;            // 0x10
};

struct Map_14130E800
{
    Size nBuckets;                      // 0x00
    Node_14130E800** ppBuckets;         // 0x08
    Size nCount;                        // 0x10
};

static inline Size Hash_14130E800(unsigned long long nKey)
{
    Size h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline Node_14130E800** Locate_14130E800(Node_14130E800** ppLink, unsigned long long nKey)
{
    Node_14130E800* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}

// Removes the entry with the key; returns the number of entries removed.
// 0x000000014130E800
Size sub_000000014130E800(Map_14130E800* pMap, const unsigned long long* pKey)
{
    if (!pMap->ppBuckets)
        return 0;
    Node_14130E800** ppLink = Locate_14130E800(&pMap->ppBuckets[Hash_14130E800(*pKey) & (pMap->nBuckets - 1)], *pKey);
    Node_14130E800* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_14130E800* pNext = pNode->pNext;
    pNode->~Node_14130E800();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --pMap->nCount;
    return 1;
}
