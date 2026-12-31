#include "D2Assert.h"

struct D2ItemDataStrc
{
    char pad000[0x18];
    unsigned int dwItemFlags;               // 0x018
};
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

struct D2PlayerDataStrc
{
    char pad000[0x220];
    Sets_140237D90 tSets;                   // 0x220
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    union
    {
        D2ItemDataStrc* pItemData;          // 0x10
        D2PlayerDataStrc* pPlayerData;      // 0x10
    };
};
struct D2GameStrc;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x268];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char pad274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char pad280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    char pad2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
};

#pragma pack(push, 1)
struct Packet87_1402C6250
{
    unsigned char nCmd;                     // 0x00
    unsigned char n01;                      // 0x01
    int nPlayerId;                          // 0x02
    unsigned int dwUnitId;                  // 0x06
    unsigned short wClass;                  // 0x0A
    unsigned char nKind;                    // 0x0C
    int nMinutes;                           // 0x0D
    unsigned int dwExtra;                   // 0x11
};
#pragma pack(pop)

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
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

void sub_00000001402C6250(D2UnitStrc* pItem, Packet87_1402C6250* pPacket);   // 0x00000001402C6250
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
struct Unit_140237D90;
bool sub_0000000140237D90(Unit_140237D90* pUnit, unsigned char nSet, unsigned int nKey, unsigned short nFlags, unsigned int nValue);   // 0x0000000140237D90
void sub_0000000140227060(D2UnitStrc* pItem);   // 0x0000000140227060
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->dwItemFlags & dwFlag;
}

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, int bNoLookup)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bNoLookup)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = pPlayer;
    return pPlayer;
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline Sets_140237D90* PLAYER_GetSets(D2UnitStrc* pUnit)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pUnit);
    if (!pPlayerData)
        return nullptr;
    return &pPlayerData->tSets;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline void Send_1402C67E0(D2ClientStrc* pClient, Packet87_1402C6250* pPacket)
{
    if (!pClient || !pPacket)
        return;
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket) + 0x15 };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}

// Tells a client about a chronicle item of its player: notes the item in the player's set the first time, sends packet 0x87
// and clears the item's flags.
// 0x00000001402C67E0
void sub_00000001402C67E0(D2ClientStrc* pClient, D2UnitStrc* pItem)
{
    if (!pClient || !pItem)
        return;
    if (!ITEMS_CheckItemFlag(pItem, 0x10000000, __LINE__, __FILE__) && !ITEMS_CheckItemFlag(pItem, 0x4000000, __LINE__, __FILE__))
        return;
    Packet87_1402C6250 tPacket = {};
    sub_00000001402C6250(pItem, &tPacket);
    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, 0);
    if (!pPlayer)
        return;
    Sets_140237D90* pSets = PLAYER_GetSets(pPlayer);
    if (!pSets || sub_000000014029BE40(pSets, tPacket.nKind, tPacket.wClass))
        sub_0000000140227060(pItem);
    else
        sub_0000000140237D90(reinterpret_cast<Unit_140237D90*>(pPlayer), tPacket.nKind, tPacket.wClass, (unsigned short)tPacket.dwExtra, tPacket.nMinutes);
    tPacket.nPlayerId = UNITS_GetUnitId(pPlayer);
    Send_1402C67E0(pClient, &tPacket);
    sub_0000000140227060(pItem);
}
