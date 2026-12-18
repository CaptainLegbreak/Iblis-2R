// 0x0000000140590160  Source/D2Game/Objects/ObjMode.cpp
// Object operate function 47 (Iblis-Codex OBJECTS_OperateFunction47_Stair): a neutral stair opens (mode 1, with the
// usual end-of-animation event); an opened one warps the player through the warp tile found in the stair's room
// or the rooms next to it. Rewritten for D2R from the disassembly: it prefers a tile in the stair's own room.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc;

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
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_0000000140491FF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTile);   // 0x0000000140491FF0

// 0x0000000140590160
int OBJECTS_OperateFunction47_Stair(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0 && UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    if (UNITS_GetUnitMode(pOp->hObject) == 0)
    {
        UNITS_ChangeAnimMode(pOp->hObject, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + 1, 0, 0, 0);
        return 1;
    }

    D2ActiveRoomStrc** ppRooms = nullptr;
    int nRooms = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRooms, &nRooms);

    D2UnitStrc* pTile = nullptr;
    for (unsigned int i = 0; i < static_cast<unsigned int>(nRooms) && !(pTile && UNITS_GetRoom(pTile) == pRoom); ++i)
    {
        for (D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRooms[i]); pUnit && !(pTile && UNITS_GetRoom(pTile) == pRoom); pUnit = sub_000000014034B4A0_GetRoomNext(pUnit))
        {
            if (UNITS_GetUnitType(pUnit) == 5)
            {
                pTile = pUnit;
            }
        }
    }

    if (pTile)
    {
        sub_0000000140491FF0(pOp->pGame, pOp->hPlayer, pTile);
    }

    return pTile != nullptr;
}
