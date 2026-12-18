// 0x00000001404A6D10  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): idles a unit: puts it into mode 1 (aimed at itself) unless it is already there, then
// reschedules its AI event a number of frames ahead (at least one).
struct D2UnitStrc;

struct D2GameStrc
{
    char pad0000[0x170];
    int dwGameFrame;                             // +0x170
};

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

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nArg); // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pTarget, int nEvent, int nFrame, int nArg5, int nArg6, int nArg7); // 0x000000014048B720

// 0x00000001404A6D10
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    const int nDelay = nFrames ? nFrames : 1;
    if (UNITS_GetUnitMode(pUnit) != 1)
    {
        D2MonsterModeEvent tEvent;
        sub_00000001404471E0_InitModeEvent(pUnit, 1, &tEvent);
        tEvent.pOwner = pUnit;
        sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
    }

    EVENT_DeleteEvent(pGame, pUnit, 2, 0);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + nDelay, 0, 0, 0);
}
