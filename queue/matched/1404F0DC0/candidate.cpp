// iblis: std:c++17
// 0x1404F14E0's body, in the unit because link-time code generation knew which registers it leaves alone
namespace {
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

    Iterator_1404F14E0(Node_1404F14E0* p, Node_1404F14E0** ppB, Node_1404F14E0** ppE)
    {
        pNode = p;
        ppEnd = ppE;
        ppBucket = ppB;
    }
};

struct Map_1404F14E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1404F14E0** pBuckets;              // 0x08

    Iterator_1404F14E0 sub_00000001404F14E0(const unsigned long long& rKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x00000001404F14E0
__declspec(noinline) Iterator_1404F14E0 Map_1404F14E0::sub_00000001404F14E0(const unsigned long long& rKey)
{
    if (!pBuckets)
        return Iterator_1404F14E0(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned long long nKey = rKey;
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_1404F14E0** ppSlot = &pBuckets[nIndex];
    for (Node_1404F14E0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    struct W_pFound_4 { Node_1404F14E0* v; }; W_pFound_4 w_pFound; w_pFound.v = *ppSlot;
    return Iterator_1404F14E0(w_pFound.v, pBuckets + (!w_pFound.v ? nBuckets : nIndex), pBuckets + nBuckets);
}
}

struct IdNode_1404F0DC0
{
    IdNode_1404F0DC0* pNext;                // 0x00
    unsigned int nId;                       // 0x08
    unsigned long long nKey;                // 0x10
};

struct IdMap_1404F0DC0
{
    unsigned long long nBuckets;            // 0x00
    IdNode_1404F0DC0** pBuckets;            // 0x08

    IdNode_1404F0DC0* Find(unsigned int nId) const
    {
        if (!pBuckets)
            return nullptr;
        unsigned long long nHash = nId;
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        IdNode_1404F0DC0** ppSlot = &pBuckets[nHash & (nBuckets - 1)];
        for (IdNode_1404F0DC0* pNode = *ppSlot; pNode && nId != pNode->nId; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Element_1404F0DC0
{
    char aUnk000[0x2B0];
    void* pValue;                           // 0x2B0
};

struct Registry_1404F0DC0
{
    char aUnk00000[0x20040];
    Map_1404F14E0 tElements;                // 0x20040
    char aUnk20050[0x403A0 - 0x20050];
    IdMap_1404F0DC0 tIds;                   // 0x403A0
};

// Sets the value of the element with the given id, when there is one.
// 0x00000001404F0DC0
void sub_00000001404F0DC0(Registry_1404F0DC0* pThis, unsigned int nId, void* pValue)
{
    if (!nId)
        return;
    IdNode_1404F0DC0* pId = pThis->tIds.Find(nId);
    if (!pId)
        return;
    Iterator_1404F14E0 tFound = pThis->tElements.sub_00000001404F14E0(pId->nKey);
    if (tFound.pNode)
        ((Element_1404F0DC0*)tFound.pNode)->pValue = pValue;
}
