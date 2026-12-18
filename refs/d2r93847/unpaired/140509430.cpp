// 0x0000000140509430  D2Game terror zones
// D2R-only (Terror Zones): the player count that scales a level. When the level is terrorized
// (0x140489B70) it is the count kept in the level's terror-zone record (pointer array at game +0x1D0, +0x2FC);
// otherwise the game's player count (0x1404251E0). D2RLoader moved the record load into a code cave (it reads a
// pointer to a larger array there); this source restores the original indexed load.

struct D2TerrorZoneLevelStrc
{
    char _unk0x000[0x2FC];
    int nPlayerCount;                                  // +0x2FC
};

struct D2GameStrc
{
    char _unk0x000[0x1D0];
    D2TerrorZoneLevelStrc* apTerrorZoneLevels[1];      // +0x1D0
};

bool sub_0000000140489B70(D2GameStrc* pGame, int nLevelId);   // 0x0000000140489B70
int sub_00000001404251E0(D2GameStrc* pGame);   // 0x00000001404251E0

// 0x0000000140509430
int sub_0000000140509430(D2GameStrc* pGame, int nLevelId)
{
    if (sub_0000000140489B70(pGame, nLevelId))
        return pGame->apTerrorZoneLevels[nLevelId]->nPlayerCount;

    return sub_00000001404251E0(pGame);
}
