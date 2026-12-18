// 0x0000000140528270  D2Game\src\Player\PlrTrade.cpp  (D2R)
// The stash object's operate function in D2R: while the stash is idle (mode 0), it only tells the player's client to
// open the stash UI (0x140480650 with 0x10); the stash itself is handled elsewhere.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140480650(D2ClientStrc* pClient, unsigned char nUi);   // 0x0000000140480650

// 0x0000000140528270
int sub_0000000140528270(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    sub_0000000140480650(SUNIT_GetClientFromPlayer(pOp->hPlayer), 0x10);
    return 1;
}
