#include "D2Assert.h"

struct Game;
struct UnitEvent;
struct Path_140383230
{
    char unk0x00[0x18];
    void* pTarget;                              // 0x18
};
struct Unit
{
    unsigned char reserved[256];
    Path_140383230* pPath;                      // 0x100
    unsigned char reserved108[0x12C - 0x108];
    int nTargetIndex;                           // 0x12C
};

void sub_0000000140378920(Game* pGame, Unit* pUnit, int nValue);   // 0x0000000140378920
void sub_0000000140377FF0(Unit* pUnit);   // 0x0000000140377FF0
void sub_00000001403790D0(Game* game, Unit* unit);   // 0x00000001403790D0
void sub_0000000140379150(Game* pGame, Unit* pUnit);   // 0x0000000140379150

// Passes the value on to 0x140378920, then clears the unit's path target and target index and runs its pending
// events.
// 0x0000000140383230
void sub_0000000140383230(Game* pGame, Unit* pUnit, int nValue)
{
    D2_ASSERT(pUnit);
    sub_0000000140378920(pGame, pUnit, nValue);
    sub_0000000140377FF0(pUnit);
    if (pUnit->pPath)
        pUnit->pPath->pTarget = 0;
    pUnit->nTargetIndex = -1;
    sub_00000001403790D0(pGame, pUnit);
    sub_0000000140379150(pGame, pUnit);
}
