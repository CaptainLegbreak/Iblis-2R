struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* pRoomCoordList;                              // 0x10
    int nMonsterId;                                // 0x18
    int nAnimMode;                                // 0x1C
    int nUnitGUID;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nMaxSearchRings;                                // 0x2C
    short nFlags;                              // 0x30
    void* p38;                              // 0x38

    D2UnkMonCreateStrc() {}
};
D2UnitStrc* D2GAME_SpawnNormalMonster(D2UnkMonCreateStrc* pArgs);   // 0x00000001403E3D80
// noalias: the link had this function's body and knew that it does not keep the pointers it gets
__declspec(noalias) int sub_0000000140314850(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pTile, int nMonsterId, int* pX, int* pY, int nFlags);   // 0x0000000140314850
void sub_00000001403D7B00(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D7B00

inline D2UnitStrc* D2GAME_SpawnMonsterInCoordList(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoordList, int nX, int nY, int nMonsterId, int nAnimMode, int nSearch, unsigned short nFlags)
{
    D2UnkMonCreateStrc tArgs;
    tArgs.p38 = nullptr;
    tArgs.nAnimMode = nAnimMode;
    tArgs.nUnitGUID = 0;
    tArgs.nMonsterId = nMonsterId;
    tArgs.pRoom = pRoom;
    tArgs.nMaxSearchRings = nSearch;
    tArgs.pGame = pGame;
    tArgs.pRoomCoordList = pCoordList;
    tArgs.nFlags = nFlags;
    tArgs.nX = nX;
    tArgs.nY = nY;
    return D2GAME_SpawnNormalMonster(&tArgs);
}

inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nSearch, unsigned short nFlags)
{
    D2UnkMonCreateStrc tArgs;
    tArgs.p38 = nullptr;
    tArgs.nAnimMode = nAnimMode;
    tArgs.nUnitGUID = 0;
    tArgs.nMonsterId = nMonsterId;
    tArgs.pRoom = pRoom;
    tArgs.nMaxSearchRings = nSearch;
    tArgs.pGame = pGame;
    tArgs.pRoomCoordList = nullptr;
    tArgs.nFlags = nFlags;
    tArgs.nX = nX;
    tArgs.nY = nY;
    return D2GAME_SpawnNormalMonster(&tArgs);
}

// Spawns a unique's body near the given spot (anywhere in the tile when there is none) and makes it the boss.
// 0x00000001403D8060
D2UnitStrc* sub_00000001403D8060(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoordList, int nX, int nY, int nMonsterId, int nFlags, unsigned short nSpawnFlags)
{
    if (!nX && !nY)
    {
        if (!sub_0000000140314850(pGame, pRoom, pCoordList, nMonsterId, &nX, &nY, nFlags))
            return nullptr;
    }

    nSpawnFlags |= 0x140;
    const int nPosX = nX;
    const int nPosY = nY;
    D2UnitStrc* pUnit;
    if (pCoordList)
    {
        pUnit = D2GAME_SpawnMonsterInCoordList(pGame, pRoom, pCoordList, nPosX, nPosY, nMonsterId, 1, -1, nSpawnFlags);
    }
    else
    {
        pUnit = D2GAME_SpawnMonster(pGame, pRoom, nPosX, nPosY, nMonsterId, 1, -1, nSpawnFlags);
        if (!pUnit)
            pUnit = D2GAME_SpawnMonster(pGame, pRoom, nPosX, nPosY, nMonsterId, 1, 5, nSpawnFlags);
    }
    if (pUnit)
        sub_00000001403D7B00(pGame, pUnit);
    return pUnit;
}
