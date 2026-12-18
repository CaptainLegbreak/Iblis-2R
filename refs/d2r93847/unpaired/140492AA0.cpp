// 0x0000000140492AA0  Source/D2Game/Monster/MonsterSpawn.cpp
// Based on Iblis-Codex MONSTERSPAWN_SpawnAtCoordinates (Source/D2Game/MONSTER/MonsterSpawn.cpp): spawns a monster at a
// position through the spawn core (0x140493CC0). D2R's spawn record has one more pointer-sized field (+0x38), zeroed.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2RoomCoordListStrc;

struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2ActiveRoomStrc* pRoom;                         // +0x08
    D2RoomCoordListStrc* pRoomCoordList;             // +0x10
    int nMonsterId;                                  // +0x18
    int nAnimMode;                                   // +0x1C
    int nUnitGUID;                                   // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nMaxSearchRings;                             // +0x2C
    short nFlags;                                    // +0x30
    void* pUnk38;                                    // +0x38
};

D2UnitStrc* sub_0000000140493CC0(D2UnkMonCreateStrc* pCreate);   // 0x0000000140493CC0

// 0x0000000140492AA0
D2UnitStrc* MONSTERSPAWN_SpawnAtCoordinates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, short nFlags)
{
    D2UnkMonCreateStrc monCreate;
    monCreate.pUnk38 = nullptr;
    monCreate.nUnitGUID = 0;
    monCreate.nMonsterId = nMonsterId;
    monCreate.nAnimMode = nAnimMode;
    monCreate.pRoom = pRoom;
    monCreate.nMaxSearchRings = -1;
    monCreate.pGame = pGame;
    monCreate.pRoomCoordList = nullptr;
    monCreate.nFlags = nFlags;
    monCreate.nX = nX;
    monCreate.nY = nY;
    return sub_0000000140493CC0(&monCreate);
}
