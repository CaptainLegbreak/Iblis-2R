// iblis: std:c++17
// 0x0000000140564DC0  Source/D2Game/Skills/SkilPal.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt31_Charge (1.14d, Source/D2Game/SKILLS/SkilPal.cpp) and D2MOO (MIT): a charger
// already in melee reach attacks at once (players) or switches to its attack mode (monsters); otherwise it remembers
// its target and runs at its run speed scaled by its velocity bonus (at least 50) plus dwCalc[1] percent.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[4];                          // +0x190
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct D2CharStatsTxt
{
    unsigned char pad0x00[0x3D];
    unsigned char nRunSpeed;                         // +0x3D
    unsigned char pad0x3E[0x92];
};

struct D2CharStatsVector
{
    D2CharStatsTxt* pData;
    Size nSize;

    __forceinline const D2CharStatsTxt& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }

    Size size() const { return nSize; }
};

struct D2DataTables
{
    unsigned char pad0x00[0x1240];
    D2CharStatsVector plrDataTbl;                    // +0x1240
};

struct D2MonStatsTxt
{
    char _unk0x00[0x6A];
    short nRun;                                      // +0x6A
};

struct D2ModeChangeStrc
{
    int nMode;                                       // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    D2UnitStrc* pTargetUnit;                         // +0x10
    int nX;                                          // +0x18
    int nY;                                          // +0x1C
    long long nUnk20;                                // +0x20
    long long nUnk28;                                // +0x28
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014034A7D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034A7D0
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int SKILLS_StartBasicAttack(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* hTarget);   // 0x0000000140438CB0
void SUNIT_SetCombatMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140491130
struct D2UnitGUIDStrc
{
    int nValue;
};

void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2UnitGUIDStrc tOwnerGUID);   // 0x000000014034F430
// iblis: differs the owner GUID is passed as a 4-byte value object (mov r8d,0xFFFFFFFF at each call, not CSE'd)
int sub_00000001401A2D90(D2UnitStrc* pUnit);   // 0x00000001401A2D90
short sub_0000000140105470(unsigned char nDataSet, int nMonsterId);   // 0x0000000140105470
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2ModeChangeStrc* pEvent);   // 0x00000001404471E0
// iblis: differs the event it fills is the D2ModeChangeStrc that the verified 0x1404475C0 takes
int sub_00000001404475C0(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange, int bClearUsedSkill);   // 0x00000001404475C0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
void sub_0000000140341830(D2DynamicPathStrc* pPath);   // 0x0000000140341830
void sub_0000000140342860(D2DynamicPathStrc* pPath, unsigned char nDistance);   // 0x0000000140342860
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity, const char* szFile, int nLine);   // 0x0000000140342AE0
// iblis: differs D2R passes the caller's file and line (r8, r9) as PATH_SetVelocity's third and fourth arguments
void sub_0000000140342A70(D2DynamicPathStrc* pPath, int nType);   // 0x0000000140342A70
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0

__forceinline const D2CharStatsTxt* DATATBLS_GetCharStatsTxtRecord(unsigned char nDataFlag, int nClass)
{
    D2DataTables* dataTable = DATATBLS_GetDataTables(nDataFlag);
    if (!(nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1586 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size())
        return &dataTable->plrDataTbl[size_t(nClass)];

    return nullptr;
}

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x0000000140564DC0
int SKILLS_SrvSt31_Charge(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
#line 890 "D2Game\\src\\Skills\\SkilPal.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
    {
        return 0;
    }

    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    if (!pPath)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    const int nReach = sub_000000014034A7D0(pUnit, pTarget);
    if (pTarget)
    {
        if (sub_0000000140348650(pUnit, pTarget, nReach, 0))
        {
            if (UNITS_GetUnitType(pUnit) == 0)
            {
                return SKILLS_StartBasicAttack(pGame, pUnit, pTarget);
            }

            SUNIT_SetCombatMode(pGame, pUnit, 1);
            sub_000000014034F430(pUnit, nullptr, D2UnitGUIDStrc{ -1 });
            const int nMonsterId = sub_0000000140105470(pGame->nDataSet, sub_00000001401A2D90(pUnit));
            const int nMode = nMonsterId != 73 ? (nMonsterId == 211 ? 5 : 4) : 5;
            D2ModeChangeStrc tEvent;
            sub_00000001404471E0_InitModeEvent(pUnit, nMode, &tEvent);
            tEvent.pTargetUnit = pTarget;
            return sub_00000001404475C0(pGame, &tEvent, 1);
        }

    }

    if (pTarget && !STATES_CheckState(pTarget, 54))
    {
        pSkill->nTargetType = UNITS_GetUnitType(pTarget);
#line 933 "D2Game\\src\\Skills\\SkilPal.cpp"
        pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    }
    else
    {
        pSkill->nTargetType = 6;
        pSkill->nTargetGUID = 0;
    }

    pSkill->nParam2 = 7;
    int nVelocity = 256;
    if (UNITS_GetUnitType(pUnit) == 0)
    {
#line 952 "D2Game\\src\\Skills\\SkilPal.cpp"
        const D2CharStatsTxt* pRecord = DATATBLS_GetCharStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
        if (pRecord)
        {
            nVelocity = pRecord->nRunSpeed << 8;
        }
    }
    else
    {
#line 960 "D2Game\\src\\Skills\\SkilPal.cpp"
        const D2MonStatsTxt* pRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
        if (pRecord)
        {
            nVelocity = pRecord->nRun << 8;
#line 964 "D2Game\\src\\Skills\\SkilPal.cpp"
            if (UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == 211)
            {
                pSkill->nParam2 = 15;
            }

            sub_0000000140341830(pPath);
            sub_0000000140342860(pPath, 20);
        }
    }

    const int nBonus = STATLIST_UnitGetStatValue(pUnit, 67, 0);
    const int nCalc = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
#line 977 "D2Game\\src\\Skills\\SkilPal.cpp"
    PATH_SetVelocity(pPath, DATATBLS_ApplyRatio(nVelocity, (nBonus > 50 ? nBonus : 50) + nCalc, 100), __FILE__, __LINE__);
    sub_0000000140342A70(pPath, 7);
    sub_0000000140340E70(pPath, pUnit, 0, 1);
    SKILLS_SetFlags(pSkill, 0x1001);
    STATES_ToggleState(pUnit, 18, 1);
    return 1;
}
