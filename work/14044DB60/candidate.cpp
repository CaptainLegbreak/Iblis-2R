#include "D2Assert.h"

// SKILLS_SrvDo047_CloakOfShadows (Iblis-Codex 1.14d 0x005D6630), D2R x64 layout from disassembly.
struct Game;
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char version;                  // 0x106
};
struct D2UnitStrc;
struct StatList;
struct Object_1402019A0;
struct Skill;
struct Unit140255130;
struct D2ActiveRoomStrc;

struct D2DataTablesStrc
{
    char pad00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2StatListStrc;
typedef void (*StateRemoveFunc)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);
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
    StateRemoveFunc pStateRemoveCallback;   // 0x28
};

struct D2SkillsTxt
{
    char pad00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    short wAuraStat[6];                     // 0x74
    unsigned int dwAuraLenCalc;             // 0x80
    unsigned int dwAuraRangeCalc;           // 0x84
    unsigned int dwAuraStatCalc[6];         // 0x88
    short nAuraState;                       // 0xA0
    short wAuraTargetState;                 // 0xA2
    char padA4[0xBA - 0xA4];
    short nPassiveStat[14];                 // 0xBA
    char padD6[2];
    unsigned int dwPassiveCalc[14];         // 0xD8
};

struct D2SrvDo47Strc
{
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nAuraTargetState;
    int nAuraStat[6];
    int nAuraStatCalcValue[6];
};

struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AURACALLBACK)(D2AuraCallbackStrc* pCallback, D2UnitStrc* pTarget);

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1610
int STATLIST_SetStatValue(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x0000000140254220
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
void sub_000000014029D440(Unit140255130* pUnit, int nState);   // 0x000000014029D440
D2StatListStrc* sub_00000001403AEF40(D2CurseStrc* pCurse);   // 0x00000001403AEF40
bool sub_00000001403ACF10(Game* game, Object_1402019A0* unit, Skill* skill, int id, int level);   // 0x00000001403ACF10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nAuraRange, unsigned int nAuraFilter, AURACALLBACK pfCallback, void* pCallbackArgs, int bSkipFlagged, const char* szFile, int nLine);   // 0x00000001403ACFE0
int sub_000000014044D9D0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x000000014044D9D0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char version, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x00000001403AEE60

// 0x000000014044DB60
int SKILLS_SrvDo047_CloakOfShadows(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = (D2SkillsTxt*)sub_000000014006CD90(pGame->version, nSkillId);
    if (!pSkillsTxtRecord || pSkillsTxtRecord->nAuraState < 0 || pSkillsTxtRecord->nAuraState >= DATATBLS_GetDataTables(pGame->version)->nStates || sub_000000014029D380(pUnit, pSkillsTxtRecord->nAuraState))
    {
        return 0;
    }

    D2CurseStrc curse = {};
    curse.pUnit = pUnit;
    curse.pTarget = pUnit;
    curse.nSkill = nSkillId;
    curse.nSkillLevel = nSkillLevel;
    curse.nDuration = sub_00000001402C1610(pGame->version, (Object_1402019A0*)pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    curse.nStat = pSkillsTxtRecord->nPassiveStat[0];
    curse.nStatValue = sub_00000001402C1610(pGame->version, (Object_1402019A0*)pUnit, pSkillsTxtRecord->dwPassiveCalc[0], nSkillId, nSkillLevel);
    curse.nState = pSkillsTxtRecord->nAuraState;
    curse.pStateRemoveCallback = (StateRemoveFunc)SKILLS_RemoveStateAndRefreshPassives;

    D2StatListStrc* pStatList = sub_00000001403AEF40(&curse);
    if (!pStatList)
    {
        return 0;
    }

    for (int i = 1; i < 14; ++i)
    {
        if (pSkillsTxtRecord->nPassiveStat[i] >= 0)
        {
            const int nValue = sub_00000001402C1610(pGame->version, (Object_1402019A0*)pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
            if (nValue)
            {
                STATLIST_SetStatValue(pGame->version, (StatList*)pStatList, pSkillsTxtRecord->nPassiveStat[i], nValue, 0);
            }
        }
    }

    STATLIST_SetStatValue(pGame->version, (StatList*)pStatList, 0x15E, nSkillId, 0);
    STATLIST_SetStatValue(pGame->version, (StatList*)pStatList, 0x15F, nSkillLevel, 0);
    sub_000000014029D440((Unit140255130*)pUnit, pSkillsTxtRecord->nAuraState);

    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= DATATBLS_GetDataTables(pGame->version)->nStates)
    {
        return 0;
    }

    D2SrvDo47Strc args;
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.nDuration = curse.nDuration;
    args.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;

    for (int i = 0; i < 6; ++i)
    {
        args.nAuraStat[i] = pSkillsTxtRecord->wAuraStat[i];
        args.nAuraStatCalcValue[i] = 0;
        if (pSkillsTxtRecord->wAuraStat[i] >= 0)
        {
            args.nAuraStatCalcValue[i] = sub_00000001402C1610(pGame->version, (Object_1402019A0*)pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
        }
    }

    if (sub_00000001403ACF10((Game*)pGame, (Object_1402019A0*)pUnit, (Skill*)pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        return 1;
    }

    const int nAuraRange = sub_00000001402C1610(pGame->version, (Object_1402019A0*)pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    const unsigned int nAuraFilter = pSkillsTxtRecord->dwAuraFilter;
    if (!pUnit)
    {
        return 1;
    }

    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = 0;
    tPosition.nY = 0;
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nAuraRange, nAuraFilter, (AURACALLBACK)sub_000000014044D9D0, &args, 1, (const char*)pUnit, 0);
    return 1;
}
