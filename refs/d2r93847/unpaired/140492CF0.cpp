struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2RoomCoordListStrc;
struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;
    D2ActiveRoomStrc* pRoom;
    D2RoomCoordListStrc* pRoomCoordList;
    int nMonsterId;
    int nAnimMode;
    int nUnitGUID;
    int nX;
    int nY;
    int nMaxSearchRings;
    short nFlags;
    void* pUnk38;
};
D2UnitStrc* sub_0000000140493CC0(D2UnkMonCreateStrc*); // 0x0000000140493CC0
// 0x0000000140492CF0
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags)
{
    D2UnkMonCreateStrc spawn;
    spawn.pUnk38 = nullptr;
    spawn.nUnitGUID = 0;
    spawn.nMonsterId = nMonsterId;
    spawn.nAnimMode = nAnimMode;
    spawn.pRoom = pRoom;
    spawn.nMaxSearchRings = nMaxSearchRings;
    spawn.pGame = pGame;
    spawn.pRoomCoordList = nullptr;
    spawn.nFlags = nFlags;
    spawn.nX = nX;
    spawn.nY = nY;
    return sub_0000000140493CC0(&spawn);
}
