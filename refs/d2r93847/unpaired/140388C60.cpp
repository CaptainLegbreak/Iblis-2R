// Inventory accessor shape follows D2MOO (MIT); the x64 field's meaning is not yet named.
struct D2InventoryStrc { char pad[0x78]; int field78; };
// 0x0000000140388C60
int sub_0000000140388C60(D2InventoryStrc* inventory)
{
    return inventory->field78;
}
