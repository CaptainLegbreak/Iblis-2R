// 0x000000014058E230  D2Game\src\Objects\ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction16_TrapDoor (1.14d 0x00581EB0). D2R returns 0 unless the door is
// neutral or open, walks the room's units through accessors, and returns whether a warp tile was found.
struct D2GameStrc;
struct D2UnitStrc;
struct D2SeedStrc;
struct D2ActiveRoomStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
void sub_0000000140491FF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pWarp);   // 0x0000000140491FF0

// 0x000000014058E230
int sub_000000014058E230(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0 && UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    if (UNITS_GetUnitMode(pOp->hObject) == 0)
    {
        UNITS_ChangeAnimMode(pOp->hObject, 2);
        return 1;
    }

    D2UnitStrc* hUnit = sub_00000001402EFD90_GetFirstUnit(UNITS_GetRoom(pOp->hObject));
    while (hUnit && UNITS_GetUnitType(hUnit) != 5)
    {
        hUnit = sub_000000014034B4A0_GetRoomNext(hUnit);
    }

    if (hUnit)
    {
        sub_0000000140491FF0(pOp->pGame, pOp->hPlayer, hUnit);
    }

    return hUnit != nullptr;
}
