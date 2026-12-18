// 0x000000014040BF30  Source/D2Game/Player/PlrMsgCheats.cpp
// The "maxvar" cheat handler (D2R-only): sets the stat 0x46 (quantity) of the items in both hands (body locations 4
// and 5) to its argument, read as a number, capped at each item's maximum (0x1403719E0), when it changes, and tells
// the client (0x14047A190); refused for an amount of 0 or less. Handler signature as the cheat table's other entries
// use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2ClientStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int sub_00000001403719E0(D2UnitStrc* pItem);   // 0x00000001403719E0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047A190(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned char nFlag, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014047A190

// 0x000000014040BF30
int PLRMSGCHEATS_CheatMaxvar(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nAmount = sub_00000001412DA3A4(szArgs);
    if (nAmount <= 0)
    {
        return 0;
    }

#line 672 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, __FILE__, __LINE__);
    int aBodyLocs[] = { 4, 5 };
    for (int nBodyLoc : aBodyLocs)
    {
        D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc);
        if (pItem)
        {
            const int nMax = sub_00000001403719E0(pItem);
            if (nMax > 0)
            {
                const int nValue = nMax < nAmount ? nMax : nAmount;
                if (nValue != STATLIST_UnitGetStatValue(pItem, 0x46, 0))
                {
                    STATLIST_SetUnitStat(pItem, 0x46, nValue, 0);
                    sub_000000014047A190(SUNIT_GetClientFromPlayer(pPlayer), pItem, 1, 0x46, nValue, 0);
                }
            }
        }
    }

    return 1;
}
