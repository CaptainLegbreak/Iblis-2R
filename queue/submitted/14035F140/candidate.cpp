#include "D2Assert.h"
struct Event{unsigned char type;char beforeArgs[0x18-1];int arg0;char beforeNext[0x38-0x1C];Event*next;};
struct Unit{int type,classId,id,mode;char beforeEvents[0x148-0x10];Event*events;char toVersion[0x1BD-0x150];unsigned char version;};
struct Game{char before[0x106];unsigned char version;char toFrame[0x170-0x107];unsigned frame;};
struct Record_1400670E0{char beforeBase[0x32];short baseId;char rest[0x1FC-0x34];};
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
struct Game_1402EB5B0;struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0*,Unit_1402EB5B0*); // 0x00000001402EB5B0
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x00000001402EC310
struct Unit_14038C060;
struct ModeEntry_14038C060{void*start;void*update;void*end;int schedule;};
ModeEntry_14038C060*sub_000000014038C060(Unit_14038C060*,int); // 0x000000014038C060
struct Tables{char before[0xF60];int monsterCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0

inline int DataTablesGetMonsterCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->monsterCount;
}

inline int UnitGetMode(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline int GetBaseId(unsigned char nVersion, int nClassId)
{
    Record_1400670E0* pStats = sub_00000001400670E0(nVersion, nClassId);
    if (!pStats)
        return nClassId;
    return pStats->baseId;
}

inline int UnitGetBaseMonster(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return -1;
    return GetBaseId(pUnit->version, pUnit->classId);
}

inline short CheckMonsterIndex(unsigned char nVersion, int nIndex)
{
    if (nIndex < 0 || nIndex >= DataTablesGetMonsterCount(nVersion))
        return -1;
    return (short)nIndex;
}

inline Event* UnitGetEventList(Unit* pUnit)
{
    if (!pUnit)
        return nullptr;
    return pUnit->events;
}

inline void EVENT_DeleteEvent(Game* pGame, Unit* pUnit, int nType, int nArg4)
{
    Event* pEvent = UnitGetEventList(pUnit);
    while (pEvent)
    {
        Event* pNext = pEvent->next;
        if (pEvent->type == nType && (nArg4 == 0 || pEvent->arg0 == nArg4))
            sub_00000001402EB5B0(reinterpret_cast<Game_1402EB5B0*>(pGame), reinterpret_cast<Unit_1402EB5B0*>(pEvent));
        pEvent = pNext;
    }
}

inline bool HasModeSchedule(Unit* pUnit, int nMode)
{
    ModeEntry_14038C060* pEntry = sub_000000014038C060(reinterpret_cast<Unit_14038C060*>(pUnit), nMode);
    if (!pEntry)
        return false;
    return pEntry->schedule ? true : false;
}

// Gives a monster its next thought two frames from now, where its mode and class allow one.
// 0x000000014035F140
void sub_000000014035F140(Game* pGame, Unit* pUnit, unsigned char bForce)
{
    EVENT_DeleteEvent(pGame, pUnit, 2, 0);
    const int nMode = UnitGetMode(pUnit);
    if (nMode == 1)
    {
        EVENT_DeleteEvent(pGame, pUnit, 2, 0);
        EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + 2, 0, 0, 0);
    }
    if (nMode != 12 && nMode != 0)
    {
        const int nBase = UnitGetBaseMonster(pUnit);
        switch (CheckMonsterIndex(pGame->version, nBase))
        {
        case 110:
        case 118:
        case 136:
        case 247:
            EVENT_DeleteEvent(pGame, pUnit, 2, 0);
            EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + 2, 0, 0, 0);
            return;
        }
        if (bForce && !HasModeSchedule(pUnit, nMode))
        {
            EVENT_DeleteEvent(pGame, pUnit, 2, 0);
            EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + 2, 0, 0, 0);
        }
    }
}
