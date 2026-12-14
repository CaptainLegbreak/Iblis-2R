#include "D2Assert.h"

struct Game;

struct D2DynamicPathStrc
{
    char aUnk00[0x34];
    int nUnk34;                                 // 0x34
};

struct Unit
{
    int type;                                   // 0x00
    char aUnk04[0x38 - 0x04];
    D2DynamicPathStrc* pDynamicPath;            // 0x38
};

struct Event_1403E3900
{
    void* p00;                                  // 0x00
    Unit* pUnit;                      // 0x08
};

void sub_0000000140378920(Game* pGame, Unit* pUnit, int nMode);   // 0x0000000140378920

// Calls 0x140378920 with 15 for the event's unit (never a tile) when its path's field at +0x34 is set; returns
// whether it did.
// 0x00000001403E3900
int sub_00000001403E3900(Game* pGame, Event_1403E3900* pEvent)
{
    Unit* pUnit = pEvent->pUnit;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    if (!pUnit->pDynamicPath->nUnk34)
        return 0;
    sub_0000000140378920(pGame, pUnit, 0xf);
    return 1;
}
