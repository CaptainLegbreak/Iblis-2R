// 0x000000014058DFD0  D2Game\src\Objects\ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction29_SlimeDoor (1.14d 0x005821A0). D2R returns 0 for a used door,
// drops the collision release and the selectable flag, and asserts the mode changed.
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
    char _unk0xA0[0x60];
    unsigned char nMode2;                            // +0x100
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
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x000000014058DFD0
int sub_000000014058DFD0(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    if (DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx)->nMode2)
    {
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx)->dwFrameCnt1 >> 8) + pOp->pGame->dwGameFrame + 1, 0, 0, 0);
    }

#line 969 "D2Game\\src\\Objects\\ObjMode.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
