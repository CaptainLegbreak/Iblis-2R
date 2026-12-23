// SKILLS_SrvDo047_CloakOfShadows
// After Iblis-Codex's SKILLS_SrvDo047_CloakOfShadows (1.14d 0x005D6630, Source/D2Game/SKILLS/SkillAss.cpp).
// D2R has 14 passive stats on a skill and passes the data version to the formula and stat helpers.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AuraCallbackStrc;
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
    short nAuraState;                       // 0xA0
    short wAuraTargetState;                 // 0xA2
    char unk0xA4[0xBA - 0xA4];
    short nPassiveStat[14];                 // 0xBA
    int dwPassiveCalc[14];                  // 0xD8
};

struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

// what the skill hands to its area callback
struct AuraStats
{
    int nSkillId;                           // 0x00
    int nSkillLevel;                        // 0x04
    int nLength;                            // 0x08
    int state;                              // 0x0C
    int aStat[6];                           // 0x10
    int aValue[6];                          // 0x28
};

struct Curse
{
    D2UnitStrc* caster;                     // 0x00
    D2UnitStrc* target;                     // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nLength;                            // 0x18
    int nStat;                              // 0x1C
    int nValue;                             // 0x20
    int state;                              // 0x24
    void* remove;                           // 0x28
};

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
struct Unit140255130;
void sub_000000014029D440(Unit140255130* pUnit, int nState);   // 0x000000014029D440
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
struct Game;
struct Skill;
bool sub_00000001403ACF10(Game* pGame, Object_1402019A0* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
unsigned char SKILLS_RemoveStateAndRefreshPassives(unsigned char nType, void* pFirst, int nValue, void* pSecond);   // 0x00000001403AEE60
struct Event_1403EACC0;
void ApplyState(Event_1403EACC0* pEvent);   // 0x00000001403AEF40
int sub_000000014044D9D0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* target);   // 0x000000014044D9D0

// The tree declares ApplyState as void; this caller uses the state list it returns.
inline StatList* SKILLS_ApplyState(Curse* pCurse)
{
    typedef StatList* (*Function)(Event_1403EACC0*);
    return reinterpret_cast<Function>(ApplyState)(reinterpret_cast<Event_1403EACC0*>(pCurse));
}

inline int SKILLS_EvaluateSkillFormula(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

__forceinline int STATES_IsValidState(unsigned char nVersion, short nState)
{
    if (nState < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return nState < g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount;
}

inline void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int nTargetFilter, int(*pCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, nTargetFilter, pCallback, pArgs, nFlags, 0, 0);
}

// 0x000000014044DB60
int SKILLS_SrvDo047_CloakOfShadows(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxtRecord || !STATES_IsValidState(pGame->nItemsTxtVersion, pSkillsTxtRecord->nAuraState) || sub_000000014029D380(pUnit, pSkillsTxtRecord->nAuraState))
        return 0;

    const int nLengthCalc = pSkillsTxtRecord->dwAuraLenCalc;
    Curse tCurse;
    tCurse.caster = pUnit;
    tCurse.target = pUnit;
    tCurse.nSkillId = nSkillId;
    tCurse.nSkillLevel = nSkillLevel;
    const int nLength = SKILLS_EvaluateSkillFormula(pGame, pUnit, nLengthCalc, nSkillId, nSkillLevel);
    const int nValueCalc = pSkillsTxtRecord->dwPassiveCalc[0];
    tCurse.nLength = nLength;
    tCurse.nStat = pSkillsTxtRecord->nPassiveStat[0];
    tCurse.nValue = SKILLS_EvaluateSkillFormula(pGame, pUnit, nValueCalc, nSkillId, nSkillLevel);
    tCurse.state = pSkillsTxtRecord->nAuraState;
    tCurse.remove = reinterpret_cast<void*>(SKILLS_RemoveStateAndRefreshPassives);

    StatList* pStatList = SKILLS_ApplyState(&tCurse);
    if (!pStatList)
        return 0;

    for (int i = 1; i < 14; ++i)
    {
        if (pSkillsTxtRecord->nPassiveStat[i] >= 0)
        {
            const int nValue = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
            if (nValue)
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, pSkillsTxtRecord->nPassiveStat[i], nValue, 0);
        }
    }

    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 350, nSkillId, 0);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 351, nSkillLevel, 0);
    sub_000000014029D440(reinterpret_cast<Unit140255130*>(pUnit), pSkillsTxtRecord->nAuraState);

    if (!STATES_IsValidState(pGame->nItemsTxtVersion, pSkillsTxtRecord->wAuraTargetState))
        return 0;

    AuraStats tArgs;
    tArgs.nSkillId = nSkillId;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nLength = tCurse.nLength;
    tArgs.state = pSkillsTxtRecord->wAuraTargetState;
    for (int i = 0; i < 6; ++i)
    {
        tArgs.aStat[i] = pSkillsTxtRecord->wAuraStat[i];
        tArgs.aValue[i] = 0;
        if (pSkillsTxtRecord->wAuraStat[i] >= 0)
            tArgs.aValue[i] = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
    }

    if (!sub_00000001403ACF10(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxtRecord), nSkillId, nSkillLevel))
    {
        const int nAuraRange = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, sub_000000014044D9D0, &tArgs, 1);
    }
    return 1;
}
