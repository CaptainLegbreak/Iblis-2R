// 0x00000001404929E0  D2GAME_SpawnMonster (Iblis-Codex MonsterSpawn.cpp, 1.14d 0x005B2F20)
// D2R spawns through the spawn core (0x140493CC0) as the verified 0x140492AA0 does, then adds the monster and
// sends it (0x1404A5800). mxl2012-d2r: "Spawn monster at room/x/y (game, room, x, y, class, ...) | 0x4929e0
// (core 0x493cc0(spawn struct*))".
// iblis: std:c++17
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
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2);   // 0x00000001404A5800

// 0x00000001404929E0
D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, int nArg8, short nFlags)
{
    D2UnkMonCreateStrc monCreate;
    monCreate.pUnk38 = nullptr;
    monCreate.nUnitGUID = 0;
    monCreate.nMonsterId = nMonsterId;
    monCreate.nAnimMode = nAnimMode;
    monCreate.pRoom = pRoom;
    monCreate.nMaxSearchRings = nMaxSearchRings;
    monCreate.pGame = pGame;
    monCreate.pRoomCoordList = nullptr;
    monCreate.nFlags = nFlags;
    monCreate.nX = nX;
    monCreate.nY = nY;
    D2UnitStrc* pMonster = sub_0000000140493CC0(&monCreate);
    if (pMonster)
    {
        sub_00000001404A5800(pGame, pMonster, UNITS_GetUnitId(pMonster, "D2Game\\src\\Monster\\MonsterSpawn.cpp", 1065), 1, 1, nArg8);
    }
    return pMonster;
}
