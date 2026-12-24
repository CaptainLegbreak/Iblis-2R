#include "D2Assert.h"

struct Game;
struct UnitEvent;
struct Path_140337960
{
    char unk0x00[0x18];
    void* pTarget;                              // 0x18
};
struct Unit
{
    unsigned char reserved[256];
    Path_140337960* pPath;                      // 0x100
    unsigned char reserved108[0x12C - 0x108];
    int nTargetIndex;                           // 0x12C
};

void sub_000000014032D230(Game* pGame, Unit* pUnit, int nValue);   // 0x000000014032D230
void sub_000000014032C900(Unit* pUnit);   // 0x000000014032C900
void sub_000000014032D9E0(Game* game, Unit* unit);   // 0x000000014032D9E0
void sub_000000014032DA60(Game* pGame, Unit* pUnit);   // 0x000000014032DA60

// Passes the value on to 0x14032D230, then clears the unit's path target and target index and runs its pending
// events.
// 0x0000000140337960
void sub_0000000140337960(Game* pGame, Unit* pUnit, int nValue)
{
    D2_ASSERT(pUnit);
    sub_000000014032D230(pGame, pUnit, nValue);
    sub_000000014032C900(pUnit);
    if (pUnit->pPath)
        pUnit->pPath->pTarget = 0;
    pUnit->nTargetIndex = -1;
    sub_000000014032D9E0(pGame, pUnit);
    sub_000000014032DA60(pGame, pUnit);
}
