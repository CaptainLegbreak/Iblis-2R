struct D2UnitStrc;
struct D2ItemsTxt { unsigned char fields[0x1C0]; };
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertItemUnit(const bool* pCheck, ...); // 0x0000000140368A60
bool AssertItemRecord(const bool* pCheck, ...); // 0x0000000140368970
bool AssertItemClass(const bool* pCheck, ...); // 0x0000000140368EE0

// 0x0000000140373610
int ITEMS_CheckIfSocketable(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return 0;

#line 4003 "D2Common\\src\\Items\\Items.cpp"
    if (UNITS_GetUnitClassId(pItem, __FILE__, __LINE__) == -1)
    {
        const bool bValid = false;
        if (AssertItemClass(&bValid))
            __debugbreak();
    }

#line 4004 "D2Common\\src\\Items\\Items.cpp"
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
    return pRow->fields[0x147];
}
