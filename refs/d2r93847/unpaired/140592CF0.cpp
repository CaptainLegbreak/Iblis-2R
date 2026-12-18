// 0x0000000140592CF0  Source/D2Game/Objects/ObjMode.cpp
// Adapted from Iblis-Codex OBJMODE_OpenTowerChest (1.14d): a neutral chest drops three magic treasure-class items,
// two healing and two mana potions, and opens (through its opening animation when the record has one).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;
struct D2ItemDropStrc;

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
    unsigned int dwFrameCnt[8];                      // +0x98
    char _unk0xB8[0x46];
    unsigned char nMode[8];                          // +0xFE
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
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
void sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0
unsigned int sub_000000014043E080(D2UnitStrc* pUnit);   // 0x000000014043E080
unsigned int sub_000000014043E120(D2UnitStrc* pUnit);   // 0x000000014043E120
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* ptGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nArg6, int nArg7);   // 0x000000014043FBF0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x0000000140592CF0
void OBJMODE_OpenTowerChest(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) == 0)
    {
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
        D2CoordStrc tCoord;
        UNITS_GetCoords(pOp->hObject, &tCoord);
        sub_00000001405930B0(pOp, 4);
        sub_00000001405930B0(pOp, 4);
        sub_00000001405930B0(pOp, 4);
        unsigned int dwCode = sub_000000014043E080(pOp->hObject);
#line 1173 "D2Game\\src\\Objects\\ObjMode.cpp"
        D2_ASSERT(dwCode);
        UNITS_SetDropItemCode(pOp->hObject, dwCode);
        int nItemLevel;
        D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 1);
        D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 1);
        dwCode = sub_000000014043E120(pOp->hObject);
#line 1178 "D2Game\\src\\Objects\\ObjMode.cpp"
        D2_ASSERT(dwCode);
        UNITS_SetDropItemCode(pOp->hObject, dwCode);
        D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 1);
        D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 1);
        if (pObjectsTxtRecord->nMode[1])
        {
            UNITS_ChangeAnimMode(pOp->hObject, 1);
            EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->dwGameFrame + 1, 0, 0, 0);
        }
        else
        {
            UNITS_ChangeAnimMode(pOp->hObject, 2);
        }
    }
}
