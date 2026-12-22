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
struct Unit_14027D6D0;
struct Params_14016D290
{
    int nCount;
    int nMax;
    short nStart;
    short nFlags;
    int nValue;
};
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit); // 0x000000014027D6D0
void sub_0000000140284D40(Unit*); // 0x140284D40
void sub_000000014016D370(Inventory*, Unit*); // 0x14016D370
void sub_0000000140194340(Unit* pPlayer, Inventory* pInventory, void* pOwner, Params_14016D290 tParams); // 0x140194340
// iblis: differs the 16-byte request is passed by value (the ABI passes a pointer to the caller's copy); declared as a pointer, this unit grows a /GS cookie the original does not have

// 0x14016D290
void sub_000000014016D290(void* pOwner, Unit* item, int nValue)
{
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    if (!player)
        return;
    Inventory* inventory = static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(player)));
    if (item && inventory && item->type == 4 && item->data) {
        ItemLink* link = &item->data->link;
        if (link && link->inventory == inventory)
            sub_0000000140284D40(item);
    }
    if (pOwner) {
        Params_14016D290 tParams;
        tParams.nCount = 1;
        tParams.nMax = 0xFF;
        tParams.nStart = static_cast<short>(nValue);
        tParams.nFlags = 0;
        tParams.nValue = nValue;
        sub_0000000140194340(player, inventory, pOwner, tParams);
    }
    if (item)
        sub_000000014016D370(inventory, item);
}
