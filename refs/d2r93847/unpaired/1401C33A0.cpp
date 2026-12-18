// 0x00000001401C33A0  Source/D2Client/Unit/Item.cpp
// Based on Iblis-Codex ITEM_ReleaseItemUnit (Source/D2Client/UNIT/Item.cpp): frees the item's graphics; a socketable
// item gives up its socketed units and frees its inventory (D2R clears the pointer first); in an act the item leaves
// its collision path and, when it is in its room, the room.
struct D2ActiveRoomStrc;
struct D2InventoryStrc;
struct D2DrlgActStrc;

struct D2UnitStrc
{
    char _unk0x00[0x90];
    D2InventoryStrc* pInventory;                     // +0x90
};

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

void sub_0000000140153010(D2UnitStrc* pUnit);   // 0x0000000140153010
int ITEMS_CheckIfSocketable(D2UnitStrc* pItem);   // 0x0000000140373610
void sub_0000000140099C40(D2UnitStrc* pUnit, int nArg);   // 0x0000000140099C40
void sub_0000000140388090(D2InventoryStrc* pInventory);   // 0x0000000140388090
void sub_0000000140348B00(D2UnitStrc* pUnit);   // 0x0000000140348B00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITROOM_IsUnitInRoom(D2ActiveRoomStrc* pRoom, D2UnitStrc* hUnit);   // 0x000000014038EF60
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0

// 0x00000001401C33A0
void ITEM_ReleaseItemUnit(D2UnitStrc* pUnit)
{
    sub_0000000140153010(pUnit);
    if (ITEMS_CheckIfSocketable(pUnit))
    {
        sub_0000000140099C40(pUnit, 0);
        D2InventoryStrc* pInventory = pUnit->pInventory;
        pUnit->pInventory = nullptr;
        if (pInventory)
        {
            sub_0000000140388090(pInventory);
        }
    }

    if (gpGlobal_007A0634)
    {
        sub_0000000140348B00(pUnit);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (UNITROOM_IsUnitInRoom(pRoom, pUnit))
        {
            UNITROOM_RemoveUnitFromRoom(pUnit);
        }
    }
}
