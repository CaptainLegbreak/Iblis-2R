// 0x00000001405906E0  Source/D2Game/Objects/ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction50_Stair and OBJECTS_OperateFunction47_Stair (1.14d ObjMode.cpp),
// 47 inlined here. D2R's stair: in mode 0 it opens (mode 1, an event after the object's frame count); in mode 2 it
// finds the warp tile in the stair's room or an adjacent one (the same walk as the teleport pad, 0x14058EAD0) and
// warps the player through it (0x140491FF0).
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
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
    char _unk0x18[0x8];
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
void sub_0000000140491FF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pWarp);   // 0x0000000140491FF0

static __forceinline int OBJECTS_OperateFunction47_Stair(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0 && UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    if (UNITS_GetUnitMode(pOp->hObject) == 0)
    {
        UNITS_ChangeAnimMode(pOp->hObject, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + (pObjectsTxtRecord->dwFrameCnt1 >> 8), 0, 0, 0);
        return 1;
    }

    D2ActiveRoomStrc** ppRoomList = nullptr;
    int nNumRooms = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nNumRooms);

    D2UnitStrc* pWarp = nullptr;
    for (unsigned int i = 0; i < (unsigned int)nNumRooms; ++i)
    {
        if (pWarp && UNITS_GetRoom(pWarp) == pRoom)
        {
            break;
        }

        for (D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRoomList[i]); pUnit; pUnit = sub_000000014034B4A0_GetRoomNext(pUnit))
        {
            if (pWarp && UNITS_GetRoom(pWarp) == pRoom)
            {
                break;
            }

            if (UNITS_GetUnitType(pUnit) == 5)
            {
                pWarp = pUnit;
            }
        }
    }

    if (pWarp)
    {
        sub_0000000140491FF0(pOp->pGame, pOp->hPlayer, pWarp);
    }

    return pWarp != nullptr;
}

// 0x00000001405906E0
int OBJECTS_OperateFunction50_Stair(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    return OBJECTS_OperateFunction47_Stair(pOp);
}
