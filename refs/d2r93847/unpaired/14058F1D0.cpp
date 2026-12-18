// 0x000000014058F1D0  D2Game\src\Objects\ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction03_Urn_Basket_Jar (1.14d 0x005866C0). D2R returns 0 for a used
// urn, drops the level lookup, the targetable flag and the collision release, and asserts the mode changed.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;                        // +0x9C
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
char sub_000000014034AD40(D2UnitStrc* pUnit);   // 0x000000014034AD40
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0
void sub_0000000140594630(D2ObjOperateFnStrc* pOp, unsigned char nTrap);   // 0x0000000140594630

// 0x000000014058F1D0
int sub_000000014058F1D0(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const D2ObjectsTxt* pRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + (pRecord->dwFrameCnt1 >> 8), 0, 0, 0);
    if ((unsigned int)SEED_RollLimitedRandomNumber(pOp->pSeed, 100) <= 20)
    {
        sub_00000001405930B0(pOp, 0);
    }

    sub_0000000140594630(pOp, sub_000000014034AD40(pOp->hObject) & 0x7F);
#line 2542 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
