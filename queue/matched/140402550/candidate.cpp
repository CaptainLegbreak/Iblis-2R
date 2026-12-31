// SKILLS_SrvDo047_CloakOfShadows
// After Iblis-Codex's SKILLS_SrvDo047_CloakOfShadows (1.14d 0x005D6630, Source/D2Game/SKILLS/SkillAss.cpp).
// D2R has 14 passive stats on a skill and passes the data version to the formula and stat helpers.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AuraCallbackStrc;
struct D2StatListStrc;
struct StatList;

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2UnitStrc;

struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    short wAuraStat[6];                     // 0x74
    int dwAuraLenCalc;                      // 0x80
    int dwAuraRangeCalc;                    // 0x84
    int dwAuraStatCalc[6];                  // 0x88
    short wAuraState;                       // 0xA0
    short wAuraTargetState;                 // 0xA2
    char unk0xA4[0xBA - 0xA4];
    short nPassiveStat[14];                 // 0xBA
    int dwPassiveCalc[14];                  // 0xD8
};

struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

// what the skill hands to its area callback
struct CloakAuraArgs
{
    int nSkillId;                           // 0x00
    int nSkillLevel;                        // 0x04
    int nLength;                            // 0x08
    int state;                              // 0x0C
    int aStat[6];                           // 0x10
    int aValue[6];                          // 0x28
};

struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void (*pStateRemoveCallback)(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x28
};

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660
struct Unit14020F2F0;
void sub_0000000140255720(Unit14020F2F0* pUnit, int nState);   // 0x0000000140255720
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
struct Game;
struct Skill;
bool sub_0000000140361200(Game* pGame, Object_1401B5340* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140361200
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags, const char* szFile, int nLine);   // 0x00000001403612D0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x0000000140363150
__declspec(noalias) D2StatListStrc* sub_0000000140363230(D2CurseStrc* pCurse);   // 0x0000000140363230
int sub_00000001404023C0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* target);   // 0x00000001404023C0

inline int SKILLS_EvaluateSkillFormula(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

__forceinline int STATES_IsValidState(unsigned char nVersion, short nState)
{
    if (nState < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return nState < g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount;
}

__forceinline void SKILLS_IterateTargetsAt(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, int(*pCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition = { UNITS_GetRoom(pUnit), nX, nY };
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them)
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, nTargetFilter, pCallback, pArgs, nFlags, nullptr, 0);
}

// 0x0000000140402550
int SKILLS_SrvDo047_CloakOfShadows(D2GameStrc* pGameArg, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2GameStrc* const& pGame = pGameArg;
    D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxtRecord || !STATES_IsValidState(pGame->nItemsTxtVersion, pSkillsTxtRecord->wAuraState) || sub_0000000140255660(pUnit, pSkillsTxtRecord->wAuraState))
        return 0;

    const int nLengthCalc = pSkillsTxtRecord->dwAuraLenCalc;
    D2CurseStrc tCurse;
    tCurse.pUnit = pUnit;
    tCurse.pTarget = pUnit;
    tCurse.nSkill = nSkillId;
    tCurse.nSkillLevel = nSkillLevel;
    const int nLength = SKILLS_EvaluateSkillFormula(pGame, pUnit, nLengthCalc, nSkillId, nSkillLevel);
    const int nValueCalc = pSkillsTxtRecord->dwPassiveCalc[0];
    tCurse.nDuration = nLength;
    tCurse.nStat = pSkillsTxtRecord->nPassiveStat[0];
    tCurse.nStatValue = SKILLS_EvaluateSkillFormula(pGame, pUnit, nValueCalc, nSkillId, nSkillLevel);
    tCurse.nState = pSkillsTxtRecord->wAuraState;
    tCurse.pStateRemoveCallback = SKILLS_RemoveStateAndRefreshPassives;

    D2StatListStrc* pStatList = sub_0000000140363230(&tCurse);
    if (!pStatList)
        return 0;

    for (int i = 1; i < 14; ++i)
    {
        if (pSkillsTxtRecord->nPassiveStat[i] >= 0)
        {
            const int nValue = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
            if (nValue)
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), pSkillsTxtRecord->nPassiveStat[i], nValue, 0);
        }
    }

    STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 350, nSkillId, 0);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 351, nSkillLevel, 0);
    sub_0000000140255720(reinterpret_cast<Unit14020F2F0*>(pUnit), pSkillsTxtRecord->wAuraState);

    if (!STATES_IsValidState(pGame->nItemsTxtVersion, pSkillsTxtRecord->wAuraTargetState))
        return 0;

    CloakAuraArgs tArgs;
    tArgs.nSkillId = nSkillId;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nLength = tCurse.nDuration;
    tArgs.state = pSkillsTxtRecord->wAuraTargetState;
    for (int i = 0; i < 6; ++i)
    {
        tArgs.aStat[i] = pSkillsTxtRecord->wAuraStat[i];
        tArgs.aValue[i] = 0;
        if (pSkillsTxtRecord->wAuraStat[i] >= 0)
            tArgs.aValue[i] = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
    }

    if (!sub_0000000140361200(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1401B5340*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxtRecord), nSkillId, nSkillLevel))
    {
        const int nAuraRange = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
        SKILLS_IterateTargetsAt(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, sub_00000001404023C0, &tArgs, 1);
    }
    return 1;
}
