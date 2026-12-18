// 0x0000000140475090  ITEMMODE_UpdateEquippedItemStats (Iblis-Codex ItemMode.cpp, 1.14d 0x0055D970)
// D2R takes (game, unit, item), reads the inventory through UNITS_GetInventory and adds the stats through
// 0x140475140 with the game's data set. D2RLoader redirected the charm test to D2RCore's IsCharmUsable (the
// original callee is probably ITEMS_IsCharmUsable, 0x14036AE00). mxl2012-d2r: "activation rounds in body-location
// order turn each usable item on (0x475090: flag cleared, insert rule, attach)".
// iblis: std:c++17

struct D2UnitStrc;
struct D2InventoryStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
unsigned char sub_000000014036CA10(D2UnitStrc* pItem);   // 0x000000014036CA10
void sub_0000000140389B60(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140389B60
int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit);   // 0x00000001403494F0
int sub_0000000140475102_IsCharmUsable(D2UnitStrc* pItem, D2UnitStrc* pPlayer);
void sub_0000000140475140(unsigned char nDataSet, D2UnitStrc* pItem, D2UnitStrc* pUnit, int bAdd);   // 0x0000000140475140

// 0x0000000140475090
void ITEMMODE_UpdateEquippedItemStats(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, "D2Game\\src\\Items\\ItemMode.cpp", 1434);
    if (!pInventory)
    {
        return;
    }

    const unsigned char nBodyLoc = sub_000000014036CA10(pItem);
    if (nBodyLoc == 0xB || nBodyLoc == 0xC)
    {
        return;
    }

    sub_0000000140389B60(pInventory, pItem);

    if (UNITS_GetAnimOrSeqMode(pItem) == 1)
    {
        sub_0000000140475140(pGame->nDataSet, pItem, pUnit, 1);
        return;
    }
    if (UNITS_GetAnimOrSeqMode(pItem) == 0 && sub_0000000140475102_IsCharmUsable(pItem, pUnit))
    {
        sub_0000000140475140(pGame->nDataSet, pItem, pUnit, 1);
    }
}
