struct D2UnitStrc;
struct D2ItemTypesTxt
{
    unsigned char pad0000[0x21];
    unsigned char nStorePage;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit); // 0x0000000140372C90
const D2ItemTypesTxt* DATATBLS_GetItemTypesTxtRecord(unsigned char nDataSet, int nType); // 0x000000014036A4B0
bool AssertItemUnit(const bool* pResult, ...); // 0x0000000140369270
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140372C10
unsigned char ITEMS_GetStorePage(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
        return 0xff;
    const int nType = ITEMS_GetPrimaryType(pUnit);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pType = DATATBLS_GetItemTypesTxtRecord(nDataSet, nType);
    if (pType && pType->nStorePage != 0xff)
        return pType->nStorePage;
    return 0xff;
}
