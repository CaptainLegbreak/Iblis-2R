// From Iblis-Codex's OBJECTS_OperateFunction34_ArcaneSanctuaryPortal (1.14d, D2Game\src\Objects\ObjMode.cpp).
// D2R operates only a neutral or open portal in the two levels it joins, and returns 1 when it acts.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc
{
    unsigned char unk0x00[0x106];
    unsigned char nDataFlag;
    unsigned char unk0x107[0x69];
    int dwGameFrame;
};
struct D2ObjectsTxt
{
    unsigned char unk0x00[0x98];
    unsigned int dwFrameCnt[8];
};
struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;
    D2UnitStrc* hObject;
    D2UnitStrc* hPlayer;
    void* pObjectregion;
    int nObjectIdx;
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void LEVEL_WarpUnit(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nDestinationLevelId, int nTileCalc);   // 0x0000000140488180
void ACT2Q4_SetPortalMode(D2GameStrc* pGame, int nLevelId);   // 0x00000001405A1150

// 0x000000014058EFA0
int OBJECTS_OperateFunction34_ArcaneSanctuaryPortal(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0 && UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
    if (nLevelId != 54 && nLevelId != 74)
    {
        return 0;
    }

    if (UNITS_GetUnitMode(pOp->hObject) == 0)
    {
        UNITS_ChangeAnimMode(pOp->hObject, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataFlag, pOp->nObjectIdx);
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->dwGameFrame + 1, 0, 0, 0);
        return 1;
    }

    if (nLevelId == 54)
    {
        LEVEL_WarpUnit(pOp->pGame, pOp->hPlayer, 74, 11);
    }
    else
    {
        LEVEL_WarpUnit(pOp->pGame, pOp->hPlayer, 54, 0);
    }

    ACT2Q4_SetPortalMode(pOp->pGame, nLevelId);
    return 1;
}
