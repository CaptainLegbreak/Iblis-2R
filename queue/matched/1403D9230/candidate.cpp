struct Game
{
    char pad000[0x170];
    int nFrame;                             // 0x170
};
struct Unit
{
    int dwUnitType;                         // 0x00
    char pad004[0xD8 - 0x04];
    Game* pGame;                            // 0xD8
};
void EVENT_ScheduleTimer(Game*,Unit*,int,unsigned,void*,int,int,int);   // 0x00000001402EC000

// Has the monster's event 7 come 75 frames from now.
// 0x00000001403D9230
void sub_00000001403D9230(Unit* pUnit, int nValue)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pGame)
        EVENT_ScheduleTimer(pUnit->pGame, pUnit, 7, pUnit->pGame->nFrame + 75, nullptr, nValue, 0, 0);
}
