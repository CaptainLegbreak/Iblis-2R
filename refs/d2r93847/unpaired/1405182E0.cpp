// 0x00000001405182E0  Source/D2Game/Quests/Quests.cpp
// Based on Iblis-Codex QUESTS_SpawnMonster (Source/D2Game/QUESTS/QUESTS.CPP): spawns a quest monster (its class mapped
// from the super unique) at a position near the unit. D2R's preset spawn takes one more (16-bit) argument and the
// function returns nothing.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

int DATATBLS_MapSuperUniqueId(unsigned char nDataSet, int nType, int nSuperUnique);   // 0x0000000140396EA0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* D2GAME_SpawnPresetMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode, short nFlags);   // 0x000000014050A050

// 0x00000001405182E0
void QUESTS_SpawnMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pPosition, int nType, int nIndex)
{
    const int nClassId = DATATBLS_MapSuperUniqueId(pGame->nDataSet, nType, nIndex);
    const int nY = pPosition->nY;
    const int nX = pPosition->nX;
    D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pUnitRoom, nX, nY);
    if (pRoom)
    {
        D2GAME_SpawnPresetMonster(pGame, pRoom, nClassId, pPosition->nX, pPosition->nY, 1, 0);
    }
}
