// iblis: std:c++17
#include "D2Assert.h"

struct Unit
{
    int type;
    int classId;
    unsigned int id;
    unsigned int mode;
};

struct Game
{
    unsigned char _unk0x00[0x106];
    unsigned char tableIndex;
    unsigned char _unk0x107[0x69];
    unsigned int frame;
};

struct D2TxtRecord_000000014029C050
{
    unsigned char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;
    unsigned char _unk0xA0[0x60];
    unsigned char nMode1;
};

struct OperateArgs_1403E6EC0
{
    Game* pGame;
    Unit* pObject;
    Unit* pPlayer;
    void* pFn;
    unsigned int nObjectId;
};

void sub_000000014027F320(Unit* pUnit, int nMode);   // 0x000000014027F320
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nIndex);   // 0x000000014029C050
void sub_0000000140336310(Game* pGame, Unit* pUnit, int nEventType, unsigned int nFrame, void* pArg, int a6, int a7, int a8);   // 0x0000000140336310

static inline unsigned int UNITS_GetUnitMode(Unit* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

// 0x00000001403E6EC0
int sub_00000001403E6EC0(OperateArgs_1403E6EC0* pOp)
{
    if (UNITS_GetUnitMode(pOp->pObject) != 0)
        return 0;

    sub_000000014027F320(pOp->pObject, 1);

    if (sub_000000014029C050(pOp->pGame->tableIndex, pOp->nObjectId)->nMode1)
    {
        sub_0000000140336310(pOp->pGame, pOp->pObject, 1, (sub_000000014029C050(pOp->pGame->tableIndex, pOp->nObjectId)->dwFrameCnt1 >> 8) + pOp->pGame->frame + 1, nullptr, 0, 0, 0);
    }

    D2_ASSERT(UNITS_GetUnitMode(pOp->pObject) != 0);
    return 1;
}
