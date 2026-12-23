extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"
struct StatList {char padding[0x1C];int flags;char gap20[0xB30-0x20];unsigned int StatFlags[2];};
struct Unit {int type;char padding[0x84];StatList* stats;char gap90[0x1BD-0x90];unsigned char tableIndex;};
struct Game;
struct D2DataTablesStrc {char padding[0x2D0];int nStatesTxtRecordCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_000000014042C5B0(Game*,Unit*,int); // 0x000000014042C5B0

struct Event_1404A6060
{
    int nFrame;                             // 0x00
};
struct Args_1404A6060
{
    Event_1404A6060* pEvent;                // 0x00
};
void sub_0000000140441530(Game* pGame, Unit* pUnit, Event_1404A6060* pEvent, int nFrame);   // 0x0000000140441530
// iblis: differs this unit declares it on its own view of the same types

// Clears state 12 from a player, monster or missile that has it, runs 0x140441530 and starts the unit's frame update.
// 0x00000001404A6060
void sub_00000001404A6060(Game* pGame, Unit* pUnit, Args_1404A6060* pArgs)
{
    Event_1404A6060* pEvent = pArgs->pEvent;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    if (pUnit) {
        switch (pUnit->type) {
        case 0: case 1: case 3: {
            unsigned char version = pUnit->tableIndex;
            D2_ASSERT(version >= 1 && version <= 3);
            if (g_aDataTables[version].pDataTables->nStatesTxtRecordCount > 12 && pUnit->stats && pUnit->stats->flags < 0
                && (pUnit->stats->StatFlags[0] & 0x1000))
                sub_000000014029D1C0((D2UnitStrc*)pUnit, 12, 0);
            break;
        }
        }
    }
    sub_0000000140441530(pGame, pUnit, pArgs->pEvent, pEvent->nFrame);
    sub_000000014042C5B0(pGame, pUnit, 1);
}
