// 0x000000014041F770  Source/D2Game/Player/PlrSave.cpp
// D2R-only (advanced stash save): writes a player's stash items: 0x14041E420 with the player's inventory added.

struct D2UnitStrc;
struct D2InventoryStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A360
int sub_000000014041E420(void* pContext, D2UnitStrc* pPlayer, D2InventoryStrc* pInventory, void* pBuffer, int nArg1, int nArg2, int nArg3);   // 0x000000014041E420

// 0x000000014041F770
int sub_000000014041F770(void* pContext, D2UnitStrc* pPlayer, void* pBuffer, int nArg1, int nArg2, int nArg3)
{
#line 2497 "D2Game\\src\\Player\\PlrSave.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, __FILE__, __LINE__);
    return sub_000000014041E420(pContext, pPlayer, pInventory, pBuffer, nArg1, nArg2, nArg3);
}
