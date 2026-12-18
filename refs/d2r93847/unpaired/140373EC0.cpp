struct D2UnitStrc;
struct D2ItemTypesTxt
{
    unsigned char pad0000[9];
    unsigned char nBody;
    unsigned char nBodyLoc1;
    unsigned char nBodyLoc2;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit); // 0x0000000140372C90
const D2ItemTypesTxt* DATATBLS_GetItemTypesTxtRecord(unsigned char nDataSet, int nType); // 0x000000014036A4B0
bool AssertItemUnit(const bool* pResult, ...); // 0x0000000140368820
bool AssertBodyLocationItemType(const bool* pResult, ...); // 0x0000000140369BB0
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140373EC0
int ITEMS_IsBodyItem(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
        return 0;
    if (UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertBodyLocationItemType(&bValid))
            __debugbreak();
    }
    if (UNITS_GetUnitType(pUnit) != 4)
        return 0;
    const int nType = ITEMS_GetPrimaryType(pUnit);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pType = DATATBLS_GetItemTypesTxtRecord(nDataSet, nType);
    if (!pType || (!pType->nBodyLoc1 && !pType->nBodyLoc2))
        return 0;
    const int nBodyType = ITEMS_GetPrimaryType(pUnit);
    const auto nBodyDataSet = UNITS_GetDataSet(pUnit);
    const auto* pBody = DATATBLS_GetItemTypesTxtRecord(nBodyDataSet, nBodyType);
    return pBody ? pBody->nBody : 0;
}
