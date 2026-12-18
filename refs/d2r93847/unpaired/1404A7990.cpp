// 0x00000001404A7990  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): UseSkillInRange: has the unit use a skill (0x1404A7BC0, inlined) at a random point around
// itself: x then y, each its position + rand(2 * range) - range.
#include "D2Assert.h"

struct D2SkillStrc;
struct D2DynamicPathStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                             // +0x00
    unsigned int nHighSeed;                            // +0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    D2UnitStrc* pUnit;                                 // +0x08
    D2UnitStrc* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    unsigned char nUnk28;                              // +0x28
    unsigned char nFlag;                               // +0x29
    unsigned short nUnk2A;                             // +0x2A
    unsigned int nUnk2C;                               // +0x2C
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
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
int sub_00000001404A7BC0_Unknown(D2GameStrc* pGame);
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID); // 0x000000014033DCD0
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue);   // 0x000000014034F430
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80
void sub_0000000140342890(D2DynamicPathStrc* pPath, bool bSet); // 0x0000000140342890
int sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
// iblis: differs it returns int: this caller returns the result; the void declarations ignore it

D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = 0x6AC690C5ULL * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return pSeed->nLowSeed;
}

static inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x00000001404A7BC0
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char bMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char nFlag)
{
    if (bMode >= 16)
    {
        if ([](...) -> bool
        {
#line 240 "D2Game\\src\\Ai\\AiTactics.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: bMode < NUM_MONSTERMODES" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return 0;
    }

    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, bMode, &tEvent);
    const int nValue = sub_00000001404A7BC0_Unknown(pGame);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    sub_000000014034F430(pUnit, pSkill, nValue);
    UNITS_SetUnitFlag40(pUnit, 1);
    sub_0000000140342890(sub_000000014034AE80(pUnit), true);
    tEvent.pOwner = pTarget;
    tEvent.nX = nX;
    tEvent.nY = nY;
    tEvent.nFlag = nFlag;
    if (sub_00000001404475C0_SetMode(pGame, &tEvent, 0))
    {
        return 1;
    }

    AITACTICS_Idle(pGame, pUnit, 10);
    return 0;
}

// 0x00000001404A7990
void sub_00000001404A7990(D2UnitStrc* pUnit, int nRange, int nSkillId, int nMode)
{
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    const int nX = UNITS_GetXPosition(pUnit) + static_cast<int>(SEED_RollLimitedRandomNumber(pSeed, 2 * nRange)) - nRange;
    const int nY = UNITS_GetYPosition(pUnit) + static_cast<int>(SEED_RollLimitedRandomNumber(pSeed, 2 * nRange)) - nRange;
    sub_00000001404A7BC0(SUNIT_GetGameFromUnit(pUnit), pUnit, nMode, nSkillId, nullptr, nX, nY, 0);
}
