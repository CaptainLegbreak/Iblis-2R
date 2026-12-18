// 0x000000014034C730  Source/D2Common/Units/Units.cpp
// Whether a monster can be targeted (D2RCore's ValidateBindDemonTarget calls it): a live, non-hidden monster
// (not in state 54, optionally not in state 143) whose monstats2 record has flag bit 2, optionally without the
// monstats spawn flag 0x40, optionally with the +0x3E flag bit 0, in a plain mode, and optionally without type
// flag 10. The monstats2 read is CmnAccess.h's checked accessor (line 841).

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x4];
    int dwAnimMode;                                  // +0x0C
    char _unk0x10[0x114];
    unsigned int dwFlags124;                         // +0x124
    unsigned int dwFlagsEx;                          // +0x128
    char _unk0x12C[0x91];
    unsigned char nDataSet;                          // +0x1BD
};

struct D2MonStatsTxt
{
    char _unk0x00[0x3C];
    unsigned char nSpawnFlags;                       // +0x3C
    char _unk0x3D[0x1];
    unsigned char n3E;                               // +0x3E
};

struct D2MonStats2Txt
{
    char _unk0x00[0xF0];
    unsigned char nModeFlagsF0;                          // +0xF0
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400975B0
bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870
extern const unsigned int gInTownMask;   // 0x0000000141D996D8
extern const unsigned int gBossSpawnMask;   // 0x0000000141D996E8
extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

// d2match: context UNITS_IsDeadInline
// CmnAccess-style copy of 0x14034C2C0 (dead or dying: flag 0x10000, or a death mode), inlined here
static __forceinline bool UNITS_IsDeadInline(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlags124 & 0x10000)
    {
        return true;
    }

    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17;
    case 1:
        return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12;
    default:
        if (pUnit->dwFlagsEx & 0x4000000)
        {
            return true;
        }
        return false;
    }
}

// CmnAccess.h's checked monstats2 accessor, inlined
static inline unsigned int MONSTATS2_TestModeFlagsF0(unsigned char nDataSet, int nClassId)
{
    const D2MonStats2Txt* ptStatsEx = DATATBLS_GetMonStats2TxtRecord(nDataSet, nClassId);
    if (!ptStatsEx)
    {
        if ([](...) -> bool
        {
#line 841 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptStatsEx" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return 0;
    }

    return ptStatsEx->nModeFlagsF0 & gInTownMask;
}

// 0x000000014034C730
bool sub_000000014034C730(D2UnitStrc* pUnit, bool bCheckState143, bool bCheckTypeFlag, bool bCheckSpawnFlag, bool bCheckFlag3E)
{
    if (!pUnit || pUnit->dwUnitType != 1)
    {
        return false;
    }

    if (bCheckState143 && STATES_CheckState(pUnit, 143))
    {
        return false;
    }

    if (STATES_CheckState(pUnit, 54))
    {
        return false;
    }

    const unsigned char nDataSet = pUnit->nDataSet;
    const int nClassId = pUnit->dwClassId;
    const D2MonStatsTxt* pMonStatsTxt = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId);
    if (!pMonStatsTxt)
    {
        return false;
    }

    if (!MONSTATS2_TestModeFlagsF0(nDataSet, nClassId))
    {
        return false;
    }

    if (bCheckSpawnFlag && (pMonStatsTxt->nSpawnFlags & gBossSpawnMask))
    {
        return false;
    }

    if (bCheckFlag3E && !(pMonStatsTxt->n3E & gdwBitMasks[0]))
    {
        return false;
    }

    if (!(pUnit->dwFlags124 & 4) && !UNITS_IsDeadInline(pUnit))
    {
        return false;
    }

    if (bCheckTypeFlag && sub_000000014038E870_CheckTypeFlag(pUnit, 10))
    {
        return false;
    }

    return true;
}
