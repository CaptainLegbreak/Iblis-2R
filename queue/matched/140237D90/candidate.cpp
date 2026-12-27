// Adds an entry to one of the three sets of a player's data, unless the set holds that key already.
struct Unit;
struct Value12_14029DB30
{
    unsigned int n0;                        // 0x00
    unsigned char n4;                       // 0x04
    unsigned short n6;                      // 0x06
    unsigned int n8;                        // 0x08

    Value12_14029DB30(unsigned int nKey, unsigned char nSet, unsigned short nFlags, unsigned int nValue) : n0(nKey), n4(nSet), n6(nFlags), n8(nValue) {}
    Value12_14029DB30(const Value12_14029DB30& t) : n0(t.n0), n4(t.n4), n6(t.n6), n8(t.n8) {} 
};
struct Entry_14029DB30
{
    unsigned int nKey;                      // 0x00
    Value12_14029DB30 tValue;               // 0x04

    Entry_14029DB30(unsigned int nNewKey, const Value12_14029DB30& t) : nKey(nNewKey), tValue(t) {}
};
struct InsertResult_14029DB30
{
    void* pNode;                            // 0x00
    void* ppBucket;                         // 0x08
    void* ppEnd;                            // 0x10
    bool bInserted;                         // 0x18

    InsertResult_14029DB30(const InsertResult_14029DB30& t);
};
struct Node_140237D90
{
    Node_140237D90* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Value12_14029DB30 tValue;               // 0x0C
};
struct HashSet_14029DB30
{
    unsigned long long nBucketCount;        // 0x00
    Node_140237D90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_14029DB30 sub_000000014029DB30(const Entry_14029DB30& tEntry);   // 0x000000014029DB30
};
struct Sets_140237D90
{
    HashSet_14029DB30 aSets[3];             // 0x00
};
inline HashSet_14029DB30* GetSet(Sets_140237D90* pSets, unsigned char nSet)
{
    switch (nSet)
    {
    case 0:
        return &pSets->aSets[0];
    case 1:
        return &pSets->aSets[1];
    case 2:
        return &pSets->aSets[2];
    }
    return nullptr;
}
static __forceinline unsigned long long HashKey(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140237D90** FindLink(Node_140237D90** ppLink, unsigned int nKey)
{
    Node_140237D90* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}
struct Iterator_140237D90
{
    Node_140237D90* pNode;                  // 0x00
    Node_140237D90** ppBucket;              // 0x08
    Node_140237D90** ppEnd;                 // 0x10

    Iterator_140237D90(Node_140237D90* p, Node_140237D90** b, Node_140237D90** e) : pNode(p), ppBucket(b), ppEnd(e) {}
    bool operator==(const Iterator_140237D90& t) const { return pNode == t.pNode; }
    bool operator!=(const Iterator_140237D90& t) const { return pNode != t.pNode; }
};
inline Iterator_140237D90 End(const HashSet_14029DB30& t) { Node_140237D90** e = t.ppBuckets + t.nBucketCount; return Iterator_140237D90(nullptr, e, e); }
inline Iterator_140237D90 Find(const HashSet_14029DB30& t, unsigned int nKey)
{
    const Iterator_140237D90 tEnd = End(t); if (!t.ppBuckets)
        return tEnd;
    Node_140237D90** ppBucket = &t.ppBuckets[HashKey(nKey) & (t.nBucketCount - 1)];
    return Iterator_140237D90(*FindLink(ppBucket, nKey), ppBucket, tEnd.ppEnd);
}
// The value under a key of one of the sets, or null.
// 0x000000014029BE40
static __declspec(noinline) Value12_14029DB30* sub_000000014029BE40(Sets_140237D90* pSets, unsigned char nSet, unsigned int nKey)
{
    HashSet_14029DB30* pSet = GetSet(pSets, nSet);
    if (!pSet)
        return nullptr;
    const Iterator_140237D90 it = Find(*pSet, nKey);
    if (it == End(*pSet))
        return nullptr;
    return &it.pNode->tValue;
}
struct PlayerData_140237D90
{
    char pad000[0x220];
    Sets_140237D90 tSets;                   // 0x220
};
struct Unit_140237D90
{
    int nType;                              // 0x00
    char pad04[0xC];
    PlayerData_140237D90* pPlayerData;      // 0x10
};
inline Sets_140237D90* GetPlayerSets(PlayerData_140237D90* p) { Sets_140237D90* pSets = nullptr; if (p) pSets = &p->tSets; return pSets; }
inline Sets_140237D90* GetSets(Unit_140237D90* pUnit)
{
    if (pUnit->nType != 0)
        return nullptr;
    PlayerData_140237D90* const p = pUnit->pPlayerData;
    return p == nullptr ? nullptr : &p->tSets;
}
// 0x0000000140237D90
bool sub_0000000140237D90(Unit_140237D90* pUnit, unsigned char nSet, unsigned int nKey, unsigned short nFlags, unsigned int nValue)
{
    Sets_140237D90* pSets = GetSets(pUnit);
    if (!pSets |\
| sub_000000014029BE40(pSets, nSet, nKey))
        return false;
    HashSet_14029DB30* pSet = GetSet(pSets, nSet);
    if (pSet)
    {
        const Value12_14029DB30 tValue(nKey, nSet, nFlags, nValue); Entry_14029DB30 tEntry(nKey, tValue);
        pSet->sub_000000014029DB30(tEntry);
    }
    return true;
}
