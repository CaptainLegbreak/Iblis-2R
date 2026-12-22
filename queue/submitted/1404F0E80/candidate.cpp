struct Node_1404F14E0
{
    Node_1404F14E0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Iterator_1404F14E0
{
    Node_1404F14E0* pNode;                  // 0x00
    Node_1404F14E0** ppBucket;              // 0x08
    Node_1404F14E0** ppEnd;                 // 0x10

    Iterator_1404F14E0(Node_1404F14E0* p, Node_1404F14E0** ppB, Node_1404F14E0** ppE);
};

struct Map_1404F14E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1404F14E0** pBuckets;              // 0x08

    Iterator_1404F14E0 sub_00000001404F14E0(const unsigned long long& rKey);   // 0x00000001404F14E0
};

struct Item_1404F0E80
{
    char unk0x000[0x2A0];
    unsigned long long nOwner;              // 0x2A0
};

struct ItemNode_1404F0E80
{
    ItemNode_1404F0E80* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    Item_1404F0E80 tValue;                  // 0x10
};

struct IdNode_1404F0E80
{
    IdNode_1404F0E80* pNext;                // 0x00
    unsigned int nKey;                      // 0x08
    unsigned long long nValue;              // 0x10
};

struct IdMap_1404F0E80
{
    unsigned long long nBuckets;            // 0x00
    IdNode_1404F0E80** ppBuckets;           // 0x08
    unsigned long long nCount;              // 0x10

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    IdNode_1404F0E80* Find(const unsigned int& nKey) const
    {
        if (!ppBuckets)
            return 0;
        IdNode_1404F0E80** ppLink = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (IdNode_1404F0E80* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return *ppLink;
    }
};

struct Registry_1404F0E80
{
    char unk0x00000[0x20038];
    int nReserved;                          // 0x20038
    int unk0x2003C;                         // 0x2003C
    Map_1404F14E0 tItems;                   // 0x20040
    char unk0x20050[0x403A0 - 0x20050];
    IdMap_1404F0E80 tItemIds;               // 0x403A0
    char unk0x403B8[0x403C0 - 0x403B8];
    IdMap_1404F0E80 tOwnerIds;              // 0x403C0

    unsigned long long sub_00000001404F0E80(unsigned int nId);
};

// Returns the owner behind an id: 1 for id 0 while the count at +0x20038 is set, the owner of the item with that id, or the
// value registered for the id itself; 0 when it is unknown.
// 0x00000001404F0E80
unsigned long long Registry_1404F0E80::sub_00000001404F0E80(unsigned int nId)
{
    if (nId == 0 && nReserved != 0)
        return 1;
    if (IdNode_1404F0E80* pId = tItemIds.Find(nId))
    {
        Iterator_1404F14E0 it = tItems.sub_00000001404F14E0(pId->nValue);
        if (it.pNode)
            return ((ItemNode_1404F0E80*)it.pNode)->tValue.nOwner;
    }
    if (IdNode_1404F0E80* pId = tOwnerIds.Find(nId))
        return pId->nValue;
    return 0;
}
