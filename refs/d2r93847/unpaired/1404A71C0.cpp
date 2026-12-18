// 0x00000001404A71C0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): puts the unit into a mode aimed at a point, after setting a path flag to 0.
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
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80
void sub_0000000140342890(D2DynamicPathStrc* pPath, bool bSet); // 0x0000000140342890

// 0x00000001404A71C0
void sub_00000001404A71C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nMode)
{
    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, nMode, &tEvent);
    sub_0000000140342890(sub_000000014034AE80(pUnit), false);
    tEvent.nX = nX;
    tEvent.nY = nY;
    sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
}
