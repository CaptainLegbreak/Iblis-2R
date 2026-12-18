// 0x0000000140451570  Source/D2Game/Unit/SUnitDmg.cpp
// Adapted from Iblis-Codex SUNITDMG_ApplyFreezeState (1.14d, Source/D2Game/UNIT/SUnitDmg.cpp) and D2MOO (MIT):
// freezes the defender for a number of frames (divided for monsters by the difficulty's freeze divisor); players,
// bosses, champions and hirelings are chilled instead.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2MonStatsTxt;
struct sub_00000001402F5800_Record;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2DifficultyLevelsTxt
{
    char _unk0x00[0x10];
    int dwMonsterFreezeDiv;                          // +0x10
};

struct D2UnitLevelSettingsStrc
{
    unsigned char nDifficulty = 0;                   // +0x00
    unsigned char nDataSet = 0;                      // +0x01
    int nField04 = 0;                                // +0x04
    unsigned char nField08 = 0;                      // +0x08
};

typedef void (*StatListRemoveCallback)(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
int MONSTERS_GetBossFlag(const D2MonStatsTxt* pRecord, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
void SUNITDMG_ApplyColdState(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nColdLength);   // 0x00000001404509B0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
int sub_0000000140449F40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140449F40
D2UnitLevelSettingsStrc sub_000000014048FF40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FF40
const D2DifficultyLevelsTxt* sub_0000000140300830(unsigned char nDataSet, unsigned char nDifficulty);   // 0x0000000140300830
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove);   // 0x00000001402F7A50
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
int sub_00000001402F5800(const sub_00000001402F5800_Record* pRecord);   // 0x00000001402F5800
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void sub_0000000140452240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140452240

// 0x0000000140451570
void SUNITDMG_ApplyFreezeState(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFreezeLength)
{
    if (nFreezeLength <= 0)
    {
        return;
    }

    switch (UNITS_GetUnitType(pDefender))
    {
    case 0:
        SUNITDMG_ApplyColdState(pAttacker, pDefender, nFreezeLength);
        return;

    case 1:
    {
        if (STATES_CheckState(pDefender, 54))
        {
            return;
        }

#line 709 "D2Game\\src\\Unit\\SUnitDmg.cpp"
        const int nClassId = static_cast<short>(UNITS_GetUnitClassId(pDefender, __FILE__, __LINE__));
        const unsigned char nDataSet = UNITS_GetDataSet(pAttacker);
        if (MONSTERS_GetBossFlag(DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId), pDefender) || sub_000000014038E870_CheckTypeFlag(pDefender, 8))
        {
            SUNITDMG_ApplyColdState(pAttacker, pDefender, nFreezeLength);
            return;
        }

        if (MONSTERS_GetHirelingAct(pDefender))
        {
            SUNITDMG_ApplyColdState(pAttacker, pDefender, nFreezeLength);
            return;
        }
        break;
    }
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, 1);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    if (sub_0000000140449F40(pGame, pDefender) >= 0)
    {
        return;
    }

    if (UNITS_GetUnitType(pDefender) == 1)
    {
        D2UnitLevelSettingsStrc tSettings;
        tSettings = sub_000000014048FF40(pGame, pDefender);
        const D2DifficultyLevelsTxt* pDifficultyLevelsTxtRecord = sub_0000000140300830(pGame->nDataSet, tSettings.nDifficulty);
#line 740 "D2Game\\src\\Unit\\SUnitDmg.cpp"
        D2_ASSERT(pDifficultyLevelsTxtRecord->dwMonsterFreezeDiv);
        nFreezeLength /= pDifficultyLevelsTxtRecord->dwMonsterFreezeDiv;
    }

    int nExpireFrame = pGame->dwGameFrame + nFreezeLength;
    if (!pStatList)
    {
        STATES_ToggleState(pDefender, 1, 1);
        const int nAttackerGUID = UNITS_GetUnitId(pAttacker, "D2Game\\src\\Unit\\SUnitDmg.cpp", 754);
        const int nAttackerType = UNITS_GetUnitType(pAttacker);
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(2, nExpireFrame, nAttackerType, nAttackerGUID);
        STATLIST_SetState(pNewStatList, 1);
        STATLIST_SetStatRemoveCallback(pNewStatList, sub_0000000140452240);
        STATLIST_MergeStatLists(pDefender, pNewStatList, 1);
    }
    else
    {
        const int nStatListExpireFrame = sub_00000001402F5800(reinterpret_cast<const sub_00000001402F5800_Record*>(pStatList));
        if (nStatListExpireFrame < nExpireFrame)
        {
            STATLIST_SetExpireFrame(pStatList, nExpireFrame);
        }
        else
        {
            nExpireFrame = nStatListExpireFrame;
        }
    }

    EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0, 0);
    if (UNITS_GetUnitType(pDefender) != 1)
    {
#line 773 "D2Game\\src\\Unit\\SUnitDmg.cpp"
        if ([](...) -> bool { static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" }; return D2_ReportAssert(&site); }()) __debugbreak();
    }

    EVENT_DeleteEvent(pGame, pDefender, 2, 0);
    EVENT_SetEvent(pGame, pDefender, 2, pGame->dwGameFrame + 1 + nFreezeLength, 0, 0, 0);
}
