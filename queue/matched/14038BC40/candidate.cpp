#include "D2Assert.h"
struct Path;
struct Stats{char u0[0x1c];int flags;};
struct Unit{int type,classId,id,mode;char u10[0x28];Path*path;char u40[0x48];Stats*stats;char u90[0x80];int hitClass;char u114[0xa9];unsigned char version;};
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};
struct MonStats{char u0[0x32];short baseId;};
struct MonStats2{char u0[0xf0];unsigned char aModeFlags[4];};
struct Tables{char u0[0x298];int states;char u2d4[0xcc4];int monsters;};
struct D2DataTablesSlotStrc{Tables*t;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
void ResetPath(Path*); // 0x0000000140225F60
// iblis: differs source-proven actual Pathpointer vs namedcanonical partialpath prefix.
MonStats2* GetMon2(unsigned char,int); // 0x0000000140067150
// iblis: differs complete ordinary recordprefix exposes nModeFlagsF0; canonicalrecordsamepointer.
MonStats* GetMon(unsigned char,int); // 0x00000001400670E0
// iblis: differs actual ordinaryrecord baseId32; canonicalsamepointer.
void EVENT_ScheduleTimer(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs full8gameplay event formals/canonicalpointeraliases.
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short u22;int velocity;unsigned char distance,done;unsigned short u2A;};
void InitMode(Unit*,int,ModeChange*); // 0x000000014038CB80
// iblis: differs same actual48B mode-change record established by submitteddefinition, opaque fullinitializer.
int D2GAME_ModeChange(Game*,ModeChange*,int); // 0x000000014038C4A0
// iblis: differs the same object under the type this unit uses
inline Path* DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->states;}
inline int MonCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->monsters;}
inline int MONSTERS_GetBaseId(Unit* pUnit)
{
    if (pUnit->type != 1)
        return -1;
    int nClassId = pUnit->classId;
    MonStats* pRecord = GetMon(pUnit->version, nClassId);
    if (pRecord)
        nClassId = pRecord->baseId;
    return nClassId;
}
inline short MONSTERS_ValidateId(unsigned char nVersion, int nMonsterId)
{
    if (nMonsterId < 0 || nMonsterId >= MonCount(nVersion))
        return -1;
    return nMonsterId;
}
inline int MONSTERS_CheckMonStats2Flag(unsigned char nVersion, int nMonsterId, int nFlag)
{
    MonStats2* pRecord = GetMon2(nVersion, nMonsterId);
    if (!pRecord)
        return 0;
    return pRecord->aModeFlags[nFlag >> 3] & (1 << (nFlag & 7));
}

inline int UNITS_GetUnitType(Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline int STATLIST_CheckState(Stats* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (!(pStatList->flags & 0x80000000))
        return 0;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5] & (1 << (nState & 31))) != 0;
}

inline int State(Unit* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        break;
    }
    if (nState < 0 || nState >= Count(pUnit->version))
        return 0;
    if (!pUnit)
        return 0;
    return STATLIST_CheckState(pUnit->stats, nState);

}

// FullprimaryMonsterMode2130, actualD2RInitMode helper replaces oldflat mode/skillclear initialization using submitted48B ABI.
// 0x14038BC40
void MONSTERMODE_EndKnockback(Game* pGame, Unit* pUnit)
{
    ResetPath(DynamicPath(pUnit));
    if (!MONSTERS_CheckMonStats2Flag(pGame->version, pUnit->classId, 3))
    {
        EVENT_ScheduleTimer(pGame, pUnit, 2, pGame->frame + 1, nullptr, 0, 0, 0);
        return;
    }

    const int nBaseId = MONSTERS_GetBaseId(pUnit);
    if (MONSTERS_ValidateId(pGame->version, nBaseId) != 78)
    {
        ModeChange tModeChange;
        InitMode(pUnit, 3, &tModeChange);
        pUnit->hitClass = 160;
        D2GAME_ModeChange(pGame, &tModeChange, 1);
        return;
    }

    int nFrame;
    if (State(pUnit, 21))
        nFrame = pGame->frame + 45;
    else
        nFrame = pGame->frame + 15;
    EVENT_ScheduleTimer(pGame, pUnit, 2, nFrame, nullptr, 0, 0, 0);
}
