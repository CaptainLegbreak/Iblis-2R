// 0x00000001405E9DA0  D2Game\src\Quests\a3q5.cpp  (D2R)
// Adapted from Iblis-Codex OBJECTS_OperateFunction44_SewerStairs (1.14d): D2R warps the player only once the
// stairs are open (mode 2) and reports success; otherwise nothing happens.
struct D2GameStrc;
struct D2UnitStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void sub_00000001405A11A0(D2ObjOperateFnStrc* pOp);   // 0x00000001405A11A0

// 0x00000001405E9DA0
int sub_00000001405E9DA0(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    sub_00000001405A11A0(pOp);
    return 1;
}
