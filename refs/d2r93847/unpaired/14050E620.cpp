// 0x000000014050E620  D2Game\src\Objects\Objects.cpp
// Object operate helper: schedules event 3 for the object 25 frames from now (EVENT_SetEvent).

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2UnitStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
};

void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x000000014050E620
void sub_000000014050E620(D2ObjOperateFnStrc* pOp)
{
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 3, pOp->pGame->dwGameFrame + 25, 0, 0, 0);
}
