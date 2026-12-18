// 0x000000014040BE20  Source/D2Game/Player/PlrMsgCheats.cpp
// The "quantity" cheat handler (D2R-only): sets the quantity (stat 0x48) of every equipped stackable item of the
// player to its argument, read as a number, capped at the item's maximum (0x1402F4B60), when it changes (through
// 0x14043EB30, which also tells the client); refused for a negative amount. Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2ClientStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
D2UnitStrc* sub_000000014038AAB0(D2UnitStrc* pItem);   // 0x000000014038AAB0
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);   // 0x000000014036CFE0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_00000001402F4B60(D2UnitStrc* pItem);   // 0x00000001402F4B60
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014043EB30(D2UnitStrc* pItem, D2ClientStrc* pClient, unsigned char nFlag, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014043EB30

// 0x000000014040BE20
int PLRMSGCHEATS_CheatQuantity(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nQuantity = sub_00000001412DA3A4(szArgs);
    if (nQuantity < 0)
    {
        return 0;
    }

#line 638 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    for (D2UnitStrc* pNode = sub_0000000140388C10_GetFirstItem(UNITS_GetInventory(pPlayer, __FILE__, __LINE__)); pNode; pNode = sub_000000014038ABA0_GetNextItem(pNode))
    {
        D2UnitStrc* pItem = sub_000000014038AAB0(pNode);
        if (ITEMS_GetInvPage(pItem) == 0xFF && UNITS_GetUnitMode(pItem) == 1)
        {
            int nMax = sub_00000001402F4B60(pItem);
            if (nMax > 0)
            {
                if (nQuantity < nMax)
                {
                    nMax = nQuantity;
                }

                if (nMax != STATLIST_UnitGetStatValue(pItem, 0x48, 0))
                {
                    sub_000000014043EB30(pItem, SUNIT_GetClientFromPlayer(pPlayer), 1, 0x48, nMax, 0);
                }
            }
        }
    }

    return 1;
}
