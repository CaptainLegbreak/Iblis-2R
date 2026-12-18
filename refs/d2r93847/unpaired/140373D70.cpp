struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0x141];
    unsigned char nAutoBelt;
};
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertNonNullItem(const bool* pResult, ...); // 0x0000000140367AA0
bool AssertItemUnit(const bool* pResult, ...); // 0x000000014036A360
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140367D10
struct D2InventoryStrc;
int INVENTORY_HasSimilarPotionInBelt(D2InventoryStrc* pInventory, D2UnitStrc* pUnit); // 0x000000014038A140
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140373D70
int ITEMS_CheckIfAutoBeltable(D2InventoryStrc* pInventory, D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        const bool bValid = pUnit != nullptr;
        if (AssertNonNullItem(&bValid))
            __debugbreak();
    }
    if (UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }

#line 2847 "D2Common\\src\\Items\\Items.cpp"
    const int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nClass);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
    }
    if (pItem->nAutoBelt)
        return 1;
    if (INVENTORY_HasSimilarPotionInBelt(pInventory, pUnit))
        return 1;
    return 0;
}
