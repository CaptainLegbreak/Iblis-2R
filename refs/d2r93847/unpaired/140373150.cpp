struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0xC8];
    unsigned int dwWeapClass;
};
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertItemUnit(const bool* pCheck, ...); // 0x0000000140368DF0
bool AssertItemRecord(const bool* pCheck, ...); // 0x0000000140367500

// 0x0000000140373150
unsigned int ITEMS_GetWeaponClassCode(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return 0;

#line 1752 "D2Common\\src\\Items\\Items.cpp"
    const int nClass = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pItem);
    const auto* pRow = DATATBLS_GetItemsTxtRecord(nDataSet, nClass);
    if (!pRow)
    {
        const bool bValid = pRow != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
        return 0;
    }
    return pRow->dwWeapClass;
}
