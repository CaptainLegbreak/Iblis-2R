// 0x000000014058EAD0  Source/D2Game/Objects/ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction27_TeleportPad and OBJMODE_TeleportToUnit (1.14d ObjMode.cpp).
// D2R walks every room of the pad's adjacency list (its own room included) for another object of the same class,
// stops as soon as a found pad lies in the pad's own room, and teleports the player next to the pad it found.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc;
struct D2ClientStrc;

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;
    int nSubtileY;
    int nSubtileWidth;
    int nSubtileHeight;
    int nTileXPos;
    int nTileYPos;
    int nTileWidth;
    int nTileHeight;
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithStep(D2ActiveRoomStrc* pRoom, D2CoordStrc* pSpawnPoint, int nUnitSize, int nMask, int bOnlyCheckSpecialArea);   // 0x0000000140362F90
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0
void sub_00000001402EFB40(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords);   // 0x00000001402EFB40
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047D2D0(D2ClientStrc* pClient, int nLevelId, unsigned short nX, unsigned short nY);   // 0x000000014047D2D0
void sub_000000014034F490(D2UnitStrc* pUnit, int bSet);   // 0x000000014034F490

// 0x000000014058EAD0
int OBJECTS_OperateFunction27_TeleportPad(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2ActiveRoomStrc** ppRoomList = nullptr;
    int nNumRooms = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nNumRooms);

    D2UnitStrc* pTarget = nullptr;
    for (unsigned int i = 0; i < (unsigned int)nNumRooms; ++i)
    {
        if (pTarget && UNITS_GetRoom(pTarget) == pRoom)
        {
            break;
        }

        for (D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRoomList[i]); pUnit; pUnit = sub_000000014034B4A0_GetRoomNext(pUnit))
        {
            if (pTarget && UNITS_GetRoom(pTarget) == pRoom)
            {
                break;
            }

#line 811 "D2Game\\src\\Objects\\ObjMode.cpp"
            if (UNITS_GetUnitType(pUnit) == 2 && pUnit != pOp->hObject && UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == UNITS_GetUnitClassId(pOp->hObject, __FILE__, __LINE__))
            {
                pTarget = pUnit;
            }
        }
    }

    if (!pTarget)
    {
        return 0;
    }

    D2ActiveRoomStrc* pTargetRoom = UNITS_GetRoom(pTarget);
    D2UnitStrc* pPlayer = pOp->hPlayer;
    D2CoordStrc tCoord;
    UNITS_GetCoords(pTarget, &tCoord);
    if (COLLISION_FindFreeSpotWithStep(pTargetRoom, &tCoord, 3, 0x1C09, 0) && SUNIT_TeleportUnit(SUNIT_GetGameFromUnit(pPlayer), pPlayer, pTargetRoom, tCoord.nX, tCoord.nY, 0, 0))
    {
        D2DrlgCoordsStrc tRoomCoords;
        sub_00000001402EFB40(pTargetRoom, &tRoomCoords);
        const int nLevelId = DUNGEON_GetLevelIdFromRoom(pTargetRoom);
        D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
        sub_000000014047D2D0(pClient, nLevelId, tRoomCoords.nTileXPos, tRoomCoords.nTileYPos);
        sub_000000014034F490(pPlayer, 1);
    }

    return 1;
}
