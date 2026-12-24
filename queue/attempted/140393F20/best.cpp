// Runs an object's operate function (objects.txt operate fn) for a player; returns 0 when the
// function handled it, 1 otherwise.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2ObjectControlStrc;

#pragma pack(push, 1)
struct D2ObjectsTxt
{
    char _unk0x000[0x15E];
    unsigned char nOperateFn;                        // +0x15E
};
#pragma pack(pop)

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;                        // +0x00
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x8];
    D2ObjectDataStrc* pObjectData;                   // +0x10
};

struct D2GameStrc
{
    char _unk0x0000[0x21D0];
    D2ObjectControlStrc* pObjectControl;             // +0x21D0
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2UnitStrc* pPlayer;                             // +0x10
    D2ObjectControlStrc* pObjectregion;              // +0x18
    int nObjectIdx;                                  // +0x20
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

typedef int(*OBJOPERATEFN)(D2ObjOperateFnStrc* pOp);

extern OBJOPERATEFN const g_0000000141573530[75];   // 0x0000000141573530

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

// 0x0000000140393F20
int sub_0000000140393F20(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pObject)
{
    D2_ASSERT(pObject);
    D2_ASSERT(pObject->dwUnitType == UNIT_OBJECT);

    unsigned char nOperateFn = pObject->pObjectData->pObjectTxt->nOperateFn;
    if (nOperateFn < 75)
    {
        OBJOPERATEFN pfOperate = g_0000000141573530[nOperateFn];
        if (pfOperate)
        {
            D2ObjOperateFnStrc tOperate;
            tOperate.pGame = pGame;
            tOperate.pObject = pObject;
            tOperate.pPlayer = pPlayer;
            UNITS_GetRoom(pObject);
            tOperate.pObjectregion = pGame->pObjectControl;
            tOperate.nObjectIdx = pObject->dwClassId;
            if (pfOperate(&tOperate))
                return 0;
        }
    }
    return 1;
}
