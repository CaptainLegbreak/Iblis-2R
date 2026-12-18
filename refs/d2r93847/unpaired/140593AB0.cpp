// 0x0000000140593AB0  Source/D2Game/Objects/ObjMode.cpp
// The blast of an exploding barrel (D2MOO OBJECTS_OperateFunction07's room walk, MIT): every living player and
// monster within 3 of the barrel takes the trap damage, and every neutral exploding barrel (object 11) within 2
// goes off in turn. The compiler inlines the chained barrel's operate function (0x14058EA20, defined below as in the
// original file, from Iblis-Codex OBJECTS_OperateFunction07_ExplodingBarrel) here, so the function calls itself.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                      // +0x98
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
int sub_0000000140324EE0(D2UnitStrc* pUnit, D2CoordStrc* pCoord, int nRange);   // 0x0000000140324EE0
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void OBJEVAL_ApplyTrapObjectDamage(D2GameStrc* pGame, D2UnitStrc* pObject, D2UnitStrc* pTarget, int nDamageType);   // 0x00000001405F2270
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

int OBJECTS_OperateFunction07_ExplodingBarrel(D2ObjOperateFnStrc* pOp, int nOperate);

// 0x0000000140593AB0
int sub_0000000140593AB0(D2ObjOperateFnStrc* pOp)
{
    D2ObjOperateFnStrc tOp = *pOp;
    D2CoordStrc tCoord;
    UNITS_GetCoords(pOp->hObject, &tCoord);

    for (D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(UNITS_GetRoom(pOp->hObject)); pUnit; pUnit = sub_000000014034B4A0_GetRoomNext(pUnit))
    {
        const int nUnitType = UNITS_GetUnitType(pUnit);
        const unsigned int nMode = UNITS_GetUnitMode(pUnit);
        if (pUnit != pOp->hObject && nUnitType != 5)
        {
            if (nUnitType == 0)
            {
                if (nMode != 17 && sub_0000000140324EE0(pUnit, &tCoord, 3))
                {
                    OBJEVAL_ApplyTrapObjectDamage(pOp->pGame, pOp->hObject, pUnit, 0);
                }
            }
            else if (nUnitType == 1)
            {
                if (nMode != 12 && sub_0000000140324EE0(pUnit, &tCoord, 3))
                {
                    OBJEVAL_ApplyTrapObjectDamage(pOp->pGame, pOp->hObject, pUnit, 0);
                }
            }
#line 2773 "D2Game\\src\\Objects\\ObjMode.cpp"
            else if (nUnitType == 2 && UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == 11 && UNITS_GetUnitMode(pUnit) == 0 && DRLG_UnitEdgeDistance(pOp->hObject, pUnit) <= 2)
            {
                tOp.hObject = pUnit;
                OBJECTS_OperateFunction07_ExplodingBarrel(&tOp, 0);
            }
        }
    }

    return 0;
}

// 0x000000014058EA20
int OBJECTS_OperateFunction07_ExplodingBarrel(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    sub_0000000140593AB0(pOp);
    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8) + 1, 0, 0, 0);

    if (!(UNITS_GetUnitMode(pOp->hObject) != 0))
    {
        if ([](...) -> bool
        {
#line 2796 "D2Game\\src\\Objects\\ObjMode.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: UnitGetMode(pObjectParam->hObject) != OBJECT_MODE_NEUTRAL" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    return 1;
}

