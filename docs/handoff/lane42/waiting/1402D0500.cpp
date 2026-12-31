#include "D2Assert.h"

struct D2GameStrc;
struct D2ClientStrc;
struct D2StatListStrc;
struct Unit;
struct Inventory;
struct Inventory_140240250;
struct StatList;
struct StatRecord;

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

int sub_0000000140227450(D2UnitStrc* pItem);   // 0x0000000140227450
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Unit* sub_0000000140240130(Inventory* pInventory, Unit* pItem, Unit* pStart);   // 0x0000000140240130
Unit* sub_000000014023FF50(Inventory_140240250* pInventory, Unit* pItem, Unit* pStart);   // 0x000000014023FF50
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_000000014022B9A0(D2UnitStrc* pItem);   // 0x000000014022B9A0
int sub_000000014022BB30(D2UnitStrc* pItem);   // 0x000000014022BB30
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void D2GAME_PACKETS_SendPacket0x3E(D2ClientStrc* pClient, D2UnitStrc* pItem, int nUnused, int nStatId, unsigned int nValue, unsigned short nStatLayer);   // 0x00000001403122E0

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70((StatList*)pStatList, (nStatId << 16) + nLayer, pRecord);
}
inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}
inline void ITEMS_SetStat(D2UnitStrc* pItem, D2ClientStrc* pClient, int nUnused, int nStatId, int nValue, unsigned short nLayer)
{
    STATLIST_SetUnitStat(pItem, nStatId, nValue, nLayer);
    if (pClient)
        D2GAME_PACKETS_SendPacket0x3E(pClient, pItem, nUnused, nStatId, nValue, nLayer);
}
inline D2UnitStrc* FindStack(D2UnitStrc* pItem, D2UnitStrc* pPlayer, D2UnitStrc* pStart)
{
    if (sub_0000000140227450(pItem))
    {
        Inventory* pInventory = (Inventory*)sub_0000000140236970((Unit*)pPlayer);
        D2UnitStrc* pFound = (D2UnitStrc*)sub_0000000140240130(pInventory, (Unit*)pItem, (Unit*)pStart);
        if (pFound)
            return pFound;
    }
    Inventory_140240250* pInventory = (Inventory_140240250*)sub_0000000140236970((Unit*)pPlayer);
    return (D2UnitStrc*)sub_000000014023FF50(pInventory, (Unit*)pItem, (Unit*)pStart);
}
inline const int& Min(const int& a, const int& b)
{
    return b < a ? b : a;
}

// The game, handed over as one pointer by value and not read here.
struct GameRef_1402D0500
{
    D2GameStrc* p;                          // 0x00
};

// Fills up the stacks in a player's inventory from an item that stacks; whether the last of the item went into one.
// 0x00000001402D0500
bool sub_00000001402D0500(GameRef_1402D0500 tGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem)
{
    D2GameStrc* const pGame = tGame.p;   // non-original: only its place on the stack is left of it
    D2UnitStrc* pTarget = FindStack(pItem, pPlayer, nullptr);
    bool bChanged = false;
    bool bAll = false;
    for (int nQuantity = STATLIST_UnitGetStatValue(pItem, 70, 0); nQuantity > 0 && pTarget;
         pTarget = FindStack(pItem, pPlayer, pTarget), nQuantity = STATLIST_UnitGetStatValue(pItem, 70, 0))
    {
        const int nThere = STATLIST_UnitGetStatValue(pTarget, 70, 0);
        const int nMax = sub_000000014022B9A0(pTarget);
        if (nThere < 0 || nMax < 0 || 0x7FFFFFFF - nThere < nQuantity)
            continue;
        const int nSum = nQuantity + nThere;
        const int nMoved = Min(nSum, nMax) - nThere;
        bAll = nSum <= nMax;
        bChanged = true;
        ITEMS_SetStat(pTarget, SUNIT_GetClientFromPlayer(pPlayer), 0, 70, nThere + nMoved, 0);
        ITEMS_SetStat(pItem, nullptr, 0, 70, nQuantity - nMoved, 0);
        if (bAll && sub_000000014022BB30(pItem))
        {
            const int nDurability = STATLIST_UnitGetStatValue(pItem, 72, 0);
            if (nDurability < STATLIST_UnitGetStatValue(pTarget, 72, 0))
                ITEMS_SetStat(pTarget, SUNIT_GetClientFromPlayer(pPlayer), 0, 72, nDurability, 0);
        }
    }
    if (bChanged)
    {
        const int nLeft = STATLIST_UnitGetStatValue(pItem, 70, 0);
        D2GAME_PACKETS_SendPacket0x3E(SUNIT_GetClientFromPlayer(pPlayer), pItem, 0, 70, nLeft, 0);
    }
    return bAll;
}
