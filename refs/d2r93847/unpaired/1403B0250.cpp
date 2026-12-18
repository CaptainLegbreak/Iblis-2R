struct D2UnitStrc;
struct D2MonStatsTxt
{
    unsigned char pad0000[0x3C];
    unsigned char nSpawnFlags;
};
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
bool AssertMonStatsRecord(const bool* pResult, ...); // 0x00000001400D1E20
extern const unsigned int gPrimeEvilMask; // 0x0000000141D996EC
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403B0250
int MONSTERS_IsPrimeEvil(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;
#line 731 "D2Common\\src\\Monsters\\Monsters.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId);
    if (!pRecord)
    {
        const bool bValid = pRecord != nullptr;
        if (AssertMonStatsRecord(&bValid))
            __debugbreak();
        return 0;
    }
    return pRecord->nSpawnFlags & gPrimeEvilMask;
}
