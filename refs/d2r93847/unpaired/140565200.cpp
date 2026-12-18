struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc*, const char*, int); // 0x000000014034A360
int sub_0000000140385BE0_FindHandItem(D2InventoryStrc*, D2UnitStrc**); // 0x0000000140385BE0
// 0x0000000140565200
int SKILLPAL_CheckHandItem(D2GameStrc*, D2UnitStrc* pUnit)
{
#line 1414 "D2Game\\src\\Skills\\SkilPal.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (pInventory && sub_0000000140385BE0_FindHandItem(pInventory, nullptr))
        return 1;
    return 0;
}
