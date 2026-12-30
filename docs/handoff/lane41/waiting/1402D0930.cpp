// Moves as much of an item's quantity as fits onto the stack it can join in the player's inventory, reports the
// item's new quantity to the player's client, and tells whether the whole quantity fitted.

struct D2GameStrc;
struct D2ClientStrc;
struct StatList;
struct StatRecord;
struct D2InventoryStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x88 - 0x18];
    StatList* stats;                    // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* stats, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
int sub_000000014022B9A0(D2UnitStrc* pItem);   // 0x000000014022B9A0
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140240250(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140240250
// iblis: differs named unit and inventory types
void sub_00000001402D4390(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nDelta);   // 0x00000001402D4390
void D2GAME_PACKETS_SendPacket0x3E(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0
// iblis: differs the same objects under the types this unit uses

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(stats, nStat << 16, pRecord);
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// 0x00000001402D0930
int sub_00000001402D0930(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem)
{
    D2UnitStrc* pStack = sub_0000000140240250(sub_0000000140236970(pPlayer), pItem);
    if (!pStack)
    {
        return 0;
    }

    const int nQuantity = STATLIST_GetBaseStat(pItem, 70);
    const int nStackQuantity = STATLIST_GetBaseStat(pStack, 70);
    const int nMaxStack = sub_000000014022B9A0(pStack);
    if (nQuantity < 0 || nStackQuantity < 0 || nMaxStack < 0 || 0x7FFFFFFF - nStackQuantity < nQuantity)
    {
        return 0;
    }

    const int nTotal = nStackQuantity + nQuantity;
    const int nMoved = (nMaxStack < nTotal ? nMaxStack : nTotal) - nStackQuantity;
    const bool bAll = nTotal <= nMaxStack;
    sub_00000001402D4390(nullptr, pPlayer, pStack, nMoved);
    sub_000000014020E6B0(pItem, 70, -nMoved);
    D2GAME_PACKETS_SendPacket0x3E(SUNIT_GetClient(pPlayer), pItem, 0, 70, STATLIST_GetBaseStat(pItem, 70), 0);
    return bAll;
}
