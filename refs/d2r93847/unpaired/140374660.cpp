struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0x142];
    unsigned char nStackable;
};
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemUnit(const bool* pResult, ...); // 0x0000000140367F50
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140367470
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140374660
unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
        return 0;

#line 2770 "D2Common\\src\\Items\\Items.cpp"
    const int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nClass);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
    }
    return pItem->nStackable;
}
