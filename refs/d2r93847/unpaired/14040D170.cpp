// 0x000000014040D170  Source/D2Game/Player/PlrMsgCheats.cpp
// The "monster" cheat handler: spawns the monster whose id is its argument (positive and below the data set's
// limit, 0x14038FC70) at the cheat position (0x142AA6054). When the position is not in the player's room
// (0x14038DFB0), 0x140418D00 finds a room for it (and may move it); the position is then clamped into that room's
// subtile bounds and the monster created there (0x140490410, unit type 2). Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x80];
    unsigned int nSubtileX;                          // +0x80
    unsigned int nSubtileY;                          // +0x84
    unsigned int nSubtileWidth;                      // +0x88
    unsigned int nSubtileHeight;                     // +0x8C
};

extern int g_0000000142AA6054;   // 0x0000000142AA6054
extern int g_0000000142AA6058;   // 0x0000000142AA6058

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int sub_000000014038FC70(unsigned char nDataSet);   // 0x000000014038FC70
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void sub_0000000140418D00(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nCollisionMask, D2ActiveRoomStrc** ppRoom);   // 0x0000000140418D00
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
// iblis: differs it returns the created unit (this caller tests it); the other caller ignores it, and the sixth argument is the room the unit is created in

inline const unsigned int& CLAMP(const unsigned int& nValue, const unsigned int& nMin, const unsigned int& nMax)
{
    return nValue < nMin ? nMin : (nValue > nMax ? nMax : nValue);
}

// 0x000000014040D170
int PLRMSGCHEATS_CheatMonster(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    int nX = g_0000000142AA6054;
    int nY = g_0000000142AA6058;
    D2CoordStrc tCoord = { nX, nY };
    if (pRoom != COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
    {
        D2ActiveRoomStrc* pFoundRoom;
        sub_0000000140418D00(pRoom, &tCoord, 3, 0x3F11, &pFoundRoom);
        nY = tCoord.nY;
        nX = tCoord.nX;
        pRoom = pFoundRoom;
    }

    if (!pRoom)
    {
        return 0;
    }

    const unsigned int nSpawnX = CLAMP(nX, pRoom->nSubtileX, pRoom->nSubtileX + pRoom->nSubtileWidth - 1);
    const unsigned int nSpawnY = CLAMP(nY, pRoom->nSubtileY, pRoom->nSubtileY + pRoom->nSubtileHeight - 1);
    const int nMonsterId = sub_00000001412DA3A4(szArgs);
    if (nMonsterId <= 0 || nMonsterId >= sub_000000014038FC70(pGame->nDataSet))
    {
        return 0;
    }

    if (!sub_0000000140490410(2, nMonsterId, nSpawnX, nSpawnY, pGame, pRoom, 1, 0, 0, nullptr))
    {
        return 0;
    }

    return 1;
}
