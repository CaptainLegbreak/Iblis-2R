// 0x00000001404A6E50  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): reschedules the unit's AI event a number of frames ahead (at least one).
struct D2UnitStrc;

struct D2GameStrc
{
    char pad0000[0x170];
    int dwGameFrame;                             // +0x170
};

void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nArg); // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pTarget, int nEvent, int nFrame, int nArg5, int nArg6, int nArg7); // 0x000000014048B720

// 0x00000001404A6E50
void sub_00000001404A6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    EVENT_DeleteEvent(pGame, pUnit, 2, 0);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + (nFrames ? nFrames : 1), 0, 0, 0);
}
