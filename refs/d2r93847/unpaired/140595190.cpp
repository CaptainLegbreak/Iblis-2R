// 0x0000000140595190  Source/D2Game/Objects/ObjMode.cpp
// Based on Iblis-Codex OBJMODE_SpawnTrapMonster (Source/D2Game/OBJECTS/ObjMode.cpp): spawns the trap's monster at the
// object, or at a free spot near it when that fails. D2R takes the monster id as a 16-bit value.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* MONSTERSPAWN_SpawnAtCoordinates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, short nFlags);   // 0x0000000140492AA0
void sub_0000000140362FD0(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, unsigned int nMask, D2ActiveRoomStrc** ppRoom);   // 0x0000000140362FD0
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0

// 0x0000000140595190
void OBJMODE_SpawnTrapMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, short nMonsterId)
{
    D2CoordStrc tCoord;
    UNITS_GetCoords(pUnit, &tCoord);

    if (!MONSTERSPAWN_SpawnAtCoordinates(pGame, UNITS_GetRoom(pUnit), tCoord.nX, tCoord.nY, nMonsterId, 1, 136))
    {
        D2ActiveRoomStrc* pRoom;
        sub_0000000140362FD0(UNITS_GetRoom(pUnit), &tCoord, 0, 0x3F11, &pRoom);
        if (pRoom)
        {
            SpawnMonster(pGame, pRoom, tCoord.nX, tCoord.nY, nMonsterId, 1, 3, 8);
        }
    }
}
