#include "D2Assert.h"
struct D2UnitStrc;
struct D2MonStats2Txt { unsigned char pad0x00[4]; unsigned char nCorpseFlags; };
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc*); // 0x000000014034AB60
int STATES_CheckStateMaskUdeadOnUnit(D2UnitStrc*); // 0x0000000140336300
int UNITS_GetUnitClassId(D2UnitStrc*, const char*, int); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc*); // 0x000000014034A0E0
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char, int); // 0x00000001400975B0
extern const unsigned int gPrimeEvilMask; // 0x0000000141D996EC
struct D2DetailedAssertSite { const char* szFile; int nLine; const char* szExpression; const char* szTitle; const char* szDetails; };
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
// 0x000000014033FBE0
int sub_000000014033FBE0(D2UnitStrc* pUnit, int bIncludeDeath)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return 0;
    if (UNITS_GetUnitMode(pUnit) != 12 && (!bIncludeDeath || UNITS_GetUnitMode(pUnit) != 0))
        return 0;
    if (STATES_CheckStateMaskUdeadOnUnit(pUnit))
        return 0;
#line 3787 "D2Common\\src\\Skills\\Skills.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2MonStats2Txt* ptStats = DATATBLS_GetMonStats2TxtRecord(nDataSet, nClassId);
    if (!ptStats)
    {
        if ([](...) -> bool
        {
#line 924 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptStats" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return 0;
    }
    const unsigned int nFlag = ptStats->nCorpseFlags & gPrimeEvilMask;
    if (nFlag)
        return 1;
    return nFlag;
}

