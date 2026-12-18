// 0x000000014048FF40  D2Game\src\Unit\SUnit.cpp
// D2R-only (Terror Zones): the level settings a unit is generated with: the game's difficulty, data set, the
// fields at +0x108 and +0x101. A monster flagged 4 (0x1405439C0) can override them through 0x140542EA0, which
// fills a larger record whose first twelve bytes are these settings.

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x101];
    unsigned char nField101;                         // +0x101
    char _unk0x102[0x2];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x1];
    int nField108;                                   // +0x108
};

struct D2UnitLevelSettingsStrc
{
    unsigned char nDifficulty = 0;                   // +0x00
    unsigned char nDataSet = 0;                      // +0x01
    int nField04 = 0;                                // +0x04
    unsigned char nField08 = 0;                      // +0x08
};

struct D2MonsterLevelOverrideStrc
{
    D2UnitLevelSettingsStrc tSettings;               // +0x00
    int nField0C = 0;                                // +0x0C
    unsigned short nField10 = 0;                     // +0x10
    int nField14 = 0;                                // +0x14
    int nField18 = 0;                                // +0x18
    unsigned short nField1C = 0;                     // +0x1C
    unsigned short nField1E = 0;                     // +0x1E
    int anField20[6] = {};                           // +0x20
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int sub_00000001405439C0(D2UnitStrc* pUnit, unsigned short nMask);   // 0x00000001405439C0
bool sub_0000000140542EA0(D2UnitStrc* pUnit, D2MonsterLevelOverrideStrc* pOverride);   // 0x0000000140542EA0

// 0x000000014048FF40
D2UnitLevelSettingsStrc sub_000000014048FF40(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitLevelSettingsStrc tSettings;
    tSettings.nDifficulty = pGame->nDifficulty;
    tSettings.nField08 = pGame->nField101;
    tSettings.nDataSet = pGame->nDataSet;
    tSettings.nField04 = pGame->nField108;

    if (UNITS_GetUnitType(pUnit) == 1 && sub_00000001405439C0(pUnit, 4))
    {
        D2MonsterLevelOverrideStrc tOverride;
        if (sub_0000000140542EA0(pUnit, &tOverride))
        {
            tSettings = tOverride.tSettings;
        }
    }

    return tSettings;
}
