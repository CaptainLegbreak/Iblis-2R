// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2ActiveRoomStrc;
struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x070
    short aAuraStat[6];                     // 0x074
    int dwAuraLenCalc;                      // 0x080
    int dwAuraRangeCalc;                    // 0x084
    int dwAuraStatCalc[6];                   // 0x088
    char unk0xA0[0x2];
    short wAuraTargetState;                 // 0x0A2
    char unk0xA4[0xF4];
    int nConsumeChargeCalc;                          // 0x198
};

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStateCount;                        // 0x2D0
    char unk0x2D4[0xFC4];
    int nItemStatCostCount;                 // 0x1298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
// iblis: differs the same object under the type this unit uses
// what the callback gets
struct SkillAuraStats
{
    int nSkillId;                           // 0x00
    int nSkillLevel;                        // 0x04
    int nLength;                            // 0x08
    int state;                              // 0x0C
    int aStat[6];                           // 0x10
    int aValue[6];                          // 0x28
};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Game;
struct Skill;
bool sub_00000001403ACF10(Game* pGame, Object_1402019A0* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
struct Owner_14046C570;
struct Unit;
int sub_000000014046C570(Owner_14046C570* pAuraCallback, Unit* pUnit);   // 0x000000014046C570

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known, 0 and 1 are what the solved callers of the same helper use
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, 0, 1);
}

inline int SKILLS_EvalCalc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline int DATATBLS_IsState(D2GameStrc* pGame, short nState)
{
    return nState >= 0 && nState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStateCount;
}

inline int DATATBLS_IsStat(D2GameStrc* pGame, short nStat)
{
    return nStat >= 0 && nStat < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostCount;
}

// Gives every aura target around the unit the skill's state with its six stats.
// 0x000000014046C640
int sub_000000014046C640(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt || !DATATBLS_IsState(pGame, pSkillsTxt->wAuraTargetState))
        return 0;
    if (!DATATBLS_IsStat(pGame, pSkillsTxt->aAuraStat[0]))
        return 0;
    SkillAuraStats tStats;
    tStats.nSkillId = nSkillId;
    tStats.nSkillLevel = nSkillLevel;
    tStats.nLength = SKILLS_EvalCalc(pGame, pUnit, pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
    tStats.state = pSkillsTxt->wAuraTargetState;
    for (int i = 0; i < 6; ++i)
    {
        tStats.aStat[i] = pSkillsTxt->aAuraStat[i];
        tStats.aValue[i] = SKILLS_EvalCalc(pGame, pUnit, pSkillsTxt->dwAuraStatCalc[i], nSkillId, nSkillLevel);
    }
    const int nRange = SKILLS_EvalCalc(pGame, pUnit, pSkillsTxt->dwAuraRangeCalc, nSkillId, nSkillLevel);
    if (!sub_00000001403ACF10(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxt), nSkillId, nSkillLevel))
        SKILLS_FindTargetsAtPosition(pGame, pUnit, 0, 0, nRange, pSkillsTxt->dwAuraFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*, D2UnitStrc*)>(sub_000000014046C570), &tStats, 1);
    return 1;
}
