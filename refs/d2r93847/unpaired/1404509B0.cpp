// 0x00000001404509B0  Source/D2Game/Unit/SUnitDmg.cpp
// Adapted from Iblis-Codex SUNITDMG_ApplyColdState and MONSTERREGION_CheckMonStats2Flag (1.14d, Source/D2Game/UNIT/
// SUnitDmg.cpp) and D2MOO (MIT): chills the defender for a length (divided for monsters by the difficulty's cold
// divisor) with the unit's cold effect on its velocity, attack and other rates; one chilled monster in five that may
// shatter gets the shatter state.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct sub_00000001402F5800_Record;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2DifficultyLevelsTxt
{
    char _unk0x00[0x14];
    int dwMonsterColdDiv;                            // +0x14
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2MonStats2Txt
{
    char _unk0x00[0x4];
    unsigned char nFlags[4];                         // +0x04
};

typedef void (*StatListRemoveCallback)(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);

extern const unsigned int gLesserUndeadClassMask;   // 0x0000000141D996DC

D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
int sub_0000000140449F40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140449F40
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
const D2DifficultyLevelsTxt* sub_0000000140300830(unsigned char nDataSet, unsigned char nDifficulty);   // 0x0000000140300830
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove);   // 0x00000001402F7A50
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
int STATLIST_SetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F3030
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140350B40
int sub_00000001402F5800(const sub_00000001402F5800_Record* pRecord);   // 0x00000001402F5800
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400975B0
void sub_00000001404521C0(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001404521C0

inline unsigned int SEED_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline unsigned int MONSTERREGION_CheckMonStats2Flag(D2UnitStrc* pUnit)
{
    const int nClassId = UNITS_GetUnitClassId(pUnit, "D2Game\\src\\Unit\\SUnitDmg.cpp", 523);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecord(nDataSet, nClassId);
#line 924 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pMonStats2TxtRecord);
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }

    return pMonStats2TxtRecord->nFlags[2] & gLesserUndeadClassMask;
}

// 0x00000001404509B0
void SUNITDMG_ApplyColdState(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nColdLength)
{
    if (nColdLength <= 0)
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, 11);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    const int nColdEffect = sub_0000000140449F40(pGame, pDefender);
    if (!nColdEffect)
    {
        return;
    }

    if (UNITS_GetUnitType(pDefender) == 1 && nColdEffect < 0)
    {
        const D2DifficultyLevelsTxt* pDifficultyLevelsTxtRecord = sub_0000000140300830(pGame->nDataSet, pGame->nDifficulty);
#line 574 "D2Game\\src\\Unit\\SUnitDmg.cpp"
        D2_ASSERT(pDifficultyLevelsTxtRecord->dwMonsterColdDiv);
        if (pDifficultyLevelsTxtRecord->dwMonsterColdDiv)
        {
            nColdLength /= pDifficultyLevelsTxtRecord->dwMonsterColdDiv;
        }
    }

    nColdLength = (nColdLength > 1) ? nColdLength : 1;
    const int nExpireFrame = pGame->dwGameFrame + nColdLength;
    if (!pStatList)
    {
        STATES_ToggleState(pDefender, 11, 1);
        const int nAttackerGUID = UNITS_GetUnitId(pAttacker, "D2Game\\src\\Unit\\SUnitDmg.cpp", 593);
        const int nAttackerType = UNITS_GetUnitType(pAttacker);
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(2, nExpireFrame, nAttackerType, nAttackerGUID);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0, 0);
        STATLIST_SetState(pNewStatList, 11);
        STATLIST_SetStatRemoveCallback(pNewStatList, sub_00000001404521C0);
        STATLIST_MergeStatLists(pDefender, pNewStatList, 1);
        STATLIST_SetStatValue(pGame->nDataSet, pNewStatList, 0x43, nColdEffect, 0);
        STATLIST_SetStatValue(pGame->nDataSet, pNewStatList, 0x44, nColdEffect, 0);
        STATLIST_SetStatValue(pGame->nDataSet, pNewStatList, 0x45, nColdEffect, 0);
        sub_0000000140350B40(pDefender, "D2Game\\src\\Unit\\SUnitDmg.cpp", 606);
    }
    else if (sub_00000001402F5800(reinterpret_cast<const sub_00000001402F5800_Record*>(pStatList)) < nExpireFrame)
    {
        STATLIST_SetExpireFrame(pStatList, nExpireFrame);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0, 0);
    }

    if (static_cast<int>(SEED_RollRandomNumberInline(UNITS_GetSeed(pDefender)) % 100) < 20 && UNITS_GetUnitType(pDefender) == 1 && !MONSTERREGION_CheckMonStats2Flag(pDefender))
    {
        STATES_ToggleState(pDefender, 0x6B, 1);
        return;
    }

    STATES_ToggleState(pDefender, 0x6B, 0);
}
