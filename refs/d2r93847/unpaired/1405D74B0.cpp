// 0x00000001405D74B0  D2Game\src\Ai\AiPet.cpp
// D2R-only (pets). Makes sure the pet's AI event (2) fires within 50 frames: (re)sets it unless one is already due
// by then.

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                   // +0x170
};

int sub_000000014048B230_GetEventFrame(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nArg);   // 0x000000014048B230
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x00000001405D74B0
void sub_00000001405D74B0_ScheduleAi(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nFrame = sub_000000014048B230_GetEventFrame(pGame, pUnit, 2, 0);
    if (nFrame <= 0 || nFrame > pGame->dwGameFrame + 50)
    {
        EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + 50, 0, 0, 0);
    }
}
