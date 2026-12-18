// 0x000000014058F5F0  D2Game\src\Objects\ObjMode.cpp  (D2R)
// Adapted from Iblis-Codex OBJECTS_OperateFunction20_WeaponRack (1.14d): an idle stand drops its weapon at its own position
// (0x1404414C0), opens, and asserts it is no longer idle; D2R leaves the targetable flag alone.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2ItemDropStrc;

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001404414C0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nItemLevel, int nArg, D2ItemDropStrc* pItemDrop);   // 0x00000001404414C0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0

// 0x000000014058F5F0
int sub_000000014058F5F0(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2CoordStrc tCoord;
    UNITS_GetCoords(pOp->hObject, &tCoord);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
    sub_00000001404414C0(pOp->pGame, pRoom, &tCoord, -1, 0, nullptr);
    UNITS_ChangeAnimMode(pOp->hObject, 2);
#line 2704 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
