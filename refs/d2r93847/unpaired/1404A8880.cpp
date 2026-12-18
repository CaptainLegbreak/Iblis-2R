// 0x00000001404A8880  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): walks the unit to a point (mode 2) after setting a path flag; when the mode change fails
// (0x1404475C0 returns 0) its AI event is dropped. Asserts the game and the unit (line 330).
#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc;

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    D2UnitStrc* pUnit;                                 // +0x08
    D2UnitStrc* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    long long nUnk28;                                  // +0x28
};

void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
int sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
// iblis: differs it returns int: this caller tests the result (eax) to drop the AI event; the void declarations ignore it
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nArg); // 0x000000014048B890
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80
void sub_0000000140342890(D2DynamicPathStrc* pPath, bool bSet); // 0x0000000140342890

// 0x00000001404A8880
int sub_00000001404A8880(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY)
{
#line 330 "D2Game\\src\\Ai\\AiTactics.cpp"
    D2_ASSERT(pGame && pUnit);
    sub_0000000140342890(sub_000000014034AE80(pUnit), true);
    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, 2, &tEvent);
    tEvent.nX = nX;
    tEvent.nY = nY;
    const int nResult = sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
    if (!nResult)
    {
        EVENT_DeleteEvent(pGame, pUnit, 2, 0);
    }

    return nResult;
}
