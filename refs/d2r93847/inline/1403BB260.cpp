struct D2UnitStrc;
struct D2MissilesTxt
{
    unsigned char pad0000[0xB8];
    unsigned char nHitClass;
};
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, unsigned int nItemId); // 0x0000000140166040
bool AssertMissileRecord(const bool* pCheck, ...); // 0x00000001403B9460
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertMissileUnit(const bool* pCheck, ...); // 0x00000001403B96A0

// 0x00000001403BB260
int MISSILE_GetHitClass(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 3)
    {
        const bool bValid = false;
        if (AssertMissileUnit(&bValid))
            __debugbreak();
    }
    if (!pItem || UNITS_GetUnitType(pItem) != 3)
        return 0;

#line 660 "D2Common\\src\\Units\\Missile.cpp"
    const int nClass = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pItem);
    const auto* pRow = DATATBLS_GetMissilesTxtRecord(nDataSet, nClass);
    if (!pRow)
    {
        const bool bValid = pRow != nullptr;
        if (AssertMissileRecord(&bValid))
            __debugbreak();
        return 0;
    }
    return pRow->nHitClass;
}
