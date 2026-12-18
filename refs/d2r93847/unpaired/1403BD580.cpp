struct D2DetailedAssertSite { const char* szFile; int nLine; const char* szExpression; const char* szTitle; const char* szDetails; };
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
void __debugbreak();
#pragma intrinsic(__debugbreak)

struct D2MissileDataStrc
{
    unsigned char pad0000[0x20];
    int nCollideUnitType;
    int nCollideUnitId;
};
struct D2UnitStrc
{
    unsigned char pad0000[0x10];
    D2MissileDataStrc* pMissileData;
};
struct D2MissilesTxt
{
    unsigned char pad0000[0x24];
    unsigned char nCollisionFlags;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* pFile, int nLine); // 0x0000000140349860
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* pFile, int nLine); // 0x000000014034A330
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId); // 0x0000000140166040
// iblis: differs this caller keeps the dataset as a byte and explicitly zero-extends it, as in 0x1401B57F0.
extern const unsigned int gdwBitMasks[]; // 0x0000000141D996D0

// 0x00000001403BD580
void sub_00000001403BD580(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    if (!pMissile || UNITS_GetUnitType(pMissile) != 3)
    {
        if ([](...) -> bool {
#line 453 "D2Common\\src\\Units\\Missile.cpp"
            static D2DetailedAssertSite site = {__FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: hMissile && UnitGetType(hMissile) == UNIT_MISSILE"};
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
    if (!pMissile || UNITS_GetUnitType(pMissile) != 3)
        return;

#line 458 "D2Common\\src\\Units\\Missile.cpp"
    const int nClass = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
    const unsigned char nSet = UNITS_GetDataSet(pMissile);
    const auto* pStats = DATATBLS_GetMissilesTxtRecord(nSet, nClass);
    if (!pStats)
    {
        if ([](...) -> bool {
#line 459 "D2Common\\src\\Units\\Missile.cpp"
            static D2DetailedAssertSite site = {__FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptStats"};
            return D2_ReportDetailedAssert(&site);
        }())
        {
            __debugbreak();
            return;
        }
        return;
    }
    if (!(pStats->nCollisionFlags & static_cast<unsigned char>(gdwBitMasks[0])))
        return;
    auto* pData = pMissile->pMissileData;
    if (!pData)
    {
        if ([](...) -> bool {
#line 467 "D2Common\\src\\Units\\Missile.cpp"
            static D2DetailedAssertSite site = {__FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptMissileData"};
            return D2_ReportDetailedAssert(&site);
        }())
        {
            __debugbreak();
            return;
        }
        return;
    }
    if (pTarget)
    {
        pData->nCollideUnitType = UNITS_GetUnitType(pTarget);
#line 476 "D2Common\\src\\Units\\Missile.cpp"
        pData->nCollideUnitId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        return;
    }
    pData->nCollideUnitId = -1;
}

