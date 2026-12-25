struct D2GameStrc
{
    char pad000[0x170];
    int nFrame;                             // 0x170
};
struct D2UnitStrc
{
    char pad000[0x0C];
    int mode;                             // 0x0C
};
struct Game;
struct Unit;
struct SlotState_14038CB80{int nSlot,nValue;D2UnitStrc* pUnit;D2UnitStrc* pTarget;void* payload;unsigned long long state20,state28;};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, SlotState_14038CB80* pChange, int nFlag);   // 0x000000014038C4A0
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x00000001402EC310

inline void Wait(D2GameStrc* pGame, D2UnitStrc* pUnit, int nValue) { EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 7, pGame->nFrame + 4, nValue, 0, 0); }
// Lets a dead or dying unit's event 7 come in four frames; a unit in mode 3 dies first.
// 0x00000001403DEA20
void sub_00000001403DEA20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nValue)
{
    if (pUnit)
    {
        if (pUnit->mode == 3)
        {
            SlotState_14038CB80 tState;
            sub_000000014038CB80(pUnit, 0, &tState);
            D2GAME_ModeChange(pGame, &tState, 1);
            Wait(pGame, pUnit, nValue);
            return;
        }
        if (pUnit->mode != 0 && pUnit->mode != 12)
            return;
    }
    Wait(pGame, pUnit, nValue);
}
