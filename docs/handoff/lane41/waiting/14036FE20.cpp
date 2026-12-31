#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ClientStrc;
struct D2GameStrc;
struct D2UnitDataStrc_14036FE20
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18, an item's
    char unk0x1C[0xF0 - 0x1C];
    D2ClientStrc* pClient;                  // 0xF0, a player's
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x08];
    D2UnitDataStrc_14036FE20* pUnitData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_140214DE0
{
    char unk0x00[0x142];
    unsigned char nQuest;               // 0x142
};
struct Unit;

int ITEMS_IsRepairable(Unit* pItem);   // 0x0000000140227300
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140228C10(Unit* item);   // 0x0000000140228C10
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
int sub_000000014022B9A0(Unit* item);   // 0x000000014022B9A0
int sub_000000014020FB70(Unit* unit);   // 0x000000014020FB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void D2GAME_PACKETS_SendPacket0x3E(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0
// iblis: differs the same objects under the types this unit uses
void D2GAME_RechargeItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D4A10
void D2GAME_RepairBrokenItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D47D0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pUnitData)
        return pItem->pUnitData->dwItemFlags & dwFlag;
    return 0;
}

inline int ITEMS_CheckIfStackable(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pItemsTxtRecord);
    return pItemsTxtRecord->nQuest;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
        return pPlayer->pUnitData->pClient;
    return nullptr;
}

__forceinline void SetItemStat(D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nStat, int nValue)
{
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    STATLIST_SetUnitStat(pItem, nStat, nValue, 0);
    if (pClient)
        D2GAME_PACKETS_SendPacket0x3E(pClient, pItem, 0 /* never read; the original value isn't known */, nStat, nValue, 0);
}

// Repairs an item: fills a stack or its durability up again and tells the player's client.
// 0x000000014036FE20
void sub_000000014036FE20(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pPlayer)
{
    if (!ITEMS_IsRepairable((Unit*)pItem))
        return;

    if (sub_0000000140228C10((Unit*)pItem) && ITEMS_CheckIfStackable(pItem))
        SetItemStat(pPlayer, pItem, 70, sub_000000014022B9A0((Unit*)pItem));

    D2GAME_RechargeItem(pGame, pPlayer, pItem);
    if (ITEMS_CheckItemFlag(pItem, 0x100))
    {
        D2GAME_RepairBrokenItem(pGame, pPlayer, pItem);
        return;
    }

    const int nMaxDurability = sub_000000014020FB70((Unit*)pItem);
    if (nMaxDurability > 0)
        SetItemStat(pPlayer, pItem, 72, nMaxDurability);
}
