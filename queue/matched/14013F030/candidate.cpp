struct Inventory;
struct ItemLink {
    Inventory* inventory;
};
struct ItemData {
    unsigned char reserved[160];
    ItemLink link;
};
struct Unit {
    int type;
    unsigned char reserved[12];
    ItemData* data;
};
struct Unit_140236970;
struct Params_14013F030
{
    int nCount;
    int nMax;
    short nStart;
    short nFlags;
    int nValue;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* sub_0000000140236970(Unit_140236970* pUnit); // 0x0000000140236970
void sub_000000014023DD50(Unit*); // 0x14023DD50
void sub_000000014013F110(Inventory*, Unit*); // 0x14013F110
void sub_000000014015D510(Unit* pPlayer, Inventory* pInventory, void* pOwner, Params_14013F030 tParams); // 0x14015D510
// iblis: differs the 16-byte request is passed by value (the ABI passes a pointer to the caller's copy); declared as a pointer, this unit grows a /GS cookie the original does not have

// 0x14013F030
void sub_000000014013F030(void* pOwner, Unit* item, int nValue)
{
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    if (!player)
        return;
    Inventory* inventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(player)));
    if (item && inventory && item->type == 4 && item->data) {
        ItemLink* link = &item->data->link;
        if (link && link->inventory == inventory)
            sub_000000014023DD50(item);
    }
    if (pOwner) {
        Params_14013F030 tParams;
        tParams.nCount = 1;
        tParams.nMax = 0xFF;
        tParams.nStart = static_cast<short>(nValue);
        tParams.nFlags = 0;
        tParams.nValue = nValue;
        sub_000000014015D510(player, inventory, pOwner, tParams);
    }
    if (item)
        sub_000000014013F110(inventory, item);
}
