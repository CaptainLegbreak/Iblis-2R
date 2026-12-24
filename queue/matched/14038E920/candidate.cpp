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

struct D2TxtRecord_0000000140254330
{
    unsigned char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;
    unsigned char _unk0xA0[0x60];
    unsigned char nMode1;
};

struct OperateArgs_14038E920
{
    Game* pGame;
    Unit* pObject;
    Unit* pPlayer;
    void* pFn;
    unsigned int nObjectId;
};

void UNITS_ChangeAnimMode(Unit* pUnit, int nMode);   // 0x0000000140238380
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
void Event(Game* pGame, Unit* pUnit, int nEventType, unsigned int nFrame, void* pArg, int a6, int a7, int a8);   // 0x00000001402EC000

static inline unsigned int UNITS_GetUnitMode(Unit* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

// 0x000000014038E920
int sub_000000014038E920(OperateArgs_14038E920* pOp)
{
    if (UNITS_GetUnitMode(pOp->pObject) != 0)
        return 0;

    UNITS_ChangeAnimMode(pOp->pObject, 1);

    if (sub_0000000140254330(pOp->pGame->tableIndex, pOp->nObjectId)->nMode1)
    {
        Event(pOp->pGame, pOp->pObject, 1, (sub_0000000140254330(pOp->pGame->tableIndex, pOp->nObjectId)->dwFrameCnt1 >> 8) + pOp->pGame->frame + 1, nullptr, 0, 0, 0);
    }

    D2_ASSERT(UNITS_GetUnitMode(pOp->pObject) != 0);
    return 1;
}
