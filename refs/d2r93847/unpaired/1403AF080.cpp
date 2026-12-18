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
bool AssertNonNullMonster(const bool* pResult, ...); // 0x00000001403AE350
extern const unsigned int gBossSpawnMask; // 0x0000000141D996E8
void __debugbreak();
#pragma intrinsic(__debugbreak)

static __forceinline int GetBossFlag(const D2MonStatsTxt* pRecord, D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        const bool bValid = pUnit != nullptr;
        if (AssertNonNullMonster(&bValid))
            __debugbreak();
        return 0;
    }
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;
    if (!pRecord)
    {
#line 336 "D2Common\\src\\Monsters\\Monsters.cpp"
        const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
        const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
        pRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId);
        if (!pRecord)
            return 0;
    }
    return pRecord->nSpawnFlags & gBossSpawnMask;
}

// 0x00000001403AF080
bool MONSTERS_IsBoss(const D2MonStatsTxt* pRecord, D2UnitStrc* pUnit)
{
#line 350 "D2Common\\src\\Monsters\\Monsters.cpp"
    const auto nClassId = static_cast<unsigned short>(UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (static_cast<unsigned short>(nClassId - 0x222) > 4)
        return GetBossFlag(pRecord, pUnit) != 0;
    return false;
}
