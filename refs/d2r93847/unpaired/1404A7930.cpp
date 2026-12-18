// 0x00000001404A7930  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): puts the unit into a mode aimed at a point.
struct D2GameStrc;
struct D2UnitStrc;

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
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0

// 0x00000001404A7930
void sub_00000001404A7930(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, nMode, &tEvent);
    tEvent.nX = nX;
    tEvent.nY = nY;
    sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
}
