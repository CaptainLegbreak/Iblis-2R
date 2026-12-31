#include "D2Assert.h"

struct Value12_14029DB30
{
    unsigned int n0;                        // 0x00
    unsigned char n4;                       // 0x04
    unsigned short n6;                      // 0x06
    unsigned int n8;                        // 0x08
};
struct Entry_14029DB30
{
    unsigned int nKey;                      // 0x00
    Value12_14029DB30 tValue;               // 0x04
};
struct InsertResult_14029DB30
{
    void* pNode;                            // 0x00
    void* ppBucket;                         // 0x08
    void* ppEnd;                            // 0x10
    bool bInserted;                         // 0x18

    InsertResult_14029DB30(const InsertResult_14029DB30& t);
};
struct Node_14029BE40
{
    Node_14029BE40* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Value12_14029DB30 tValue;               // 0x0C
};
struct HashSet_14029DB30
{
    unsigned long long nBucketCount;        // 0x00
    Node_14029BE40** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_14029DB30 sub_000000014029DB30(const Entry_14029DB30& tEntry);   // 0x000000014029DB30
};
struct Sets_14029BE40
{
    HashSet_14029DB30 aSets[3];             // 0x00
};
inline HashSet_14029DB30* GetSet(Sets_14029BE40* pSets, unsigned char nSet)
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
inline Node_14029BE40** FindLink(Node_14029BE40** ppLink, unsigned int nKey)
{
    Node_14029BE40* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}
struct Iterator_14029BE40
{
    Node_14029BE40* pNode;                  // 0x00
    Node_14029BE40** ppBucket;              // 0x08
    Node_14029BE40** ppEnd;                 // 0x10

    Iterator_14029BE40(Node_14029BE40* p, Node_14029BE40** b, Node_14029BE40** e) : pNode(p), ppBucket(b), ppEnd(e) {}
    bool operator==(const Iterator_14029BE40& t) const { return pNode == t.pNode; }
    bool operator!=(const Iterator_14029BE40& t) const { return pNode != t.pNode; }
};
inline Iterator_14029BE40 End(const HashSet_14029DB30& t) { Node_14029BE40** e = t.ppBuckets + t.nBucketCount; return Iterator_14029BE40(nullptr, e, e); }
inline Iterator_14029BE40 Find(const HashSet_14029DB30& t, unsigned int nKey)
{
    const Iterator_14029BE40 tEnd = End(t); if (!t.ppBuckets)
        return tEnd;
    Node_14029BE40** ppBucket = &t.ppBuckets[HashKey(nKey) & (t.nBucketCount - 1)];
    return Iterator_14029BE40(*FindLink(ppBucket, nKey), ppBucket, tEnd.ppEnd);
}
// The callee's own verified body, so that the registers it leaves alone are known to the caller.
// 0x000000014029BE40
static __declspec(noinline) Value12_14029DB30* sub_000000014029BE40(Sets_14029BE40* pSets, unsigned char nSet, unsigned int nKey)
{
    HashSet_14029DB30* pSet = GetSet(pSets, nSet);
    if (!pSet)
        return nullptr;
    const Iterator_14029BE40 it = Find(*pSet, nKey);
    if (it == End(*pSet))
        return nullptr;
    return &it.pNode->tValue;
}

struct D2ClientStrc
{
    int nClientId;                          // 0x00
    char unk0x04[0x14];
    void* pViewer;                          // 0x18
};
struct D2ItemViewers
{
    char unk0x00[8];
    void* apViewers[8];                     // 0x08
};
struct D2ItemDataStrc
{
    char unk0x00[0xD0];
    D2ItemViewers* pViewers;                // 0xD0
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
    char unk0xF8[0x128];
    Sets_14029BE40 tSets;                   // 0x220
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2ItemDataStrc* pItemData;
    };
};
struct D2GameStrc
{
    char unk0x00[0x101];
    unsigned char nGameType;                // 0x101
};
#pragma pack(push, 1)
struct D2GSPacketSrv87
{
    unsigned short nHeader;                 // 0x00
    int nPlayerId;                          // 0x02
    int nItemId;                            // 0x06
    unsigned short nKey;                    // 0x0A
    unsigned char nSet;                     // 0x0C
    unsigned int nDay;                      // 0x0D
    unsigned int nFlags;                    // 0x11
};
#pragma pack(pop)
struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830

void sub_00000001402C6250(D2UnitStrc* pItem, D2GSPacketSrv87* pPacket);   // 0x00000001402C6250
bool sub_0000000140237D90(D2UnitStrc* pUnit, unsigned char nSet, unsigned int nKey, unsigned short nFlags, unsigned int nValue);   // 0x0000000140237D90
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
        return pPlayer->pPlayerData->pClient;
    return nullptr;

}

struct ViewerArray
{
    void* a[8];

    void** begin() { return a; }
    void** end() { return a + 8; }
};

inline void** ITEMS_GetViewers(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
        return pItem->pItemData->pViewers->apViewers;
    return nullptr;

}

inline int FindViewer(void** pBegin, void* pViewer)
{
    void** pEnd = pBegin + 8;
    for (void** p = pBegin; p != pEnd; ++p)
    {
        if (*p == pViewer)
            return static_cast<int>(p - pBegin);
    }
    return -1;

}

inline Sets_14029BE40* PLAYER_GetSets(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    D2PlayerDataStrc* pData = pUnit->pPlayerData;
    if (!pData)
        return nullptr;
    return &pData->tSets;

}

// Tells a player's client that the player found an item, and notes the item in the player's sets.
// 0x00000001402C63D0
void sub_00000001402C63D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem)
{
    if (!pItem)
        return;
    D2ItemViewers* pViewers = pItem->pItemData->pViewers;
    if (!pViewers)
        return;
    if (pGame->nGameType != 2 && pGame->nGameType != 3)
    {
        D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
        if (!pClient)
            return;
        void* pViewer = pClient->pViewer;
        if (static_cast<unsigned int>(FindViewer(ITEMS_GetViewers(pItem), pViewer)) > 8)
            return;
    }
    D2GSPacketSrv87 tPacket;
    sub_00000001402C6250(pItem, &tPacket);
    Sets_14029BE40* pSets = PLAYER_GetSets(pPlayer);
    if (pSets)
    {
        if (!sub_000000014029BE40(pSets, tPacket.nSet, tPacket.nKey))
            sub_0000000140237D90(pPlayer, tPacket.nSet, tPacket.nKey, static_cast<unsigned short>(tPacket.nFlags), tPacket.nDay);
    }
    tPacket.nPlayerId = pPlayer->dwUnitId;
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket + 1) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}
