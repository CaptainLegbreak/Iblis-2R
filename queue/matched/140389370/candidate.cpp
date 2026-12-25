#include "D2Assert.h"

struct StatList;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    void* pMonsterData;                     // 0x010
    char unk0x018[0x70];
    StatList* stats;                  // 0x088
    char unk0x090[0x94];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    int dwOwnerGUID;                   // 0x12C
    char unk0x130[0x84];
    unsigned char unk0x1B4;                 // 0x1B4
    char unk0x1B5[8];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DifficultyLevelsTxt
{
    char unk0x00[0x0C];
    int nMonsterSkillBonus;                 // 0x0C
    char unk0x10[0x74];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x14F8];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;   // 0x14F8
    unsigned long long nDifficultyLevelsTxtRecordCount;   // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;
    void* pReserved;
};

struct StatRecord;

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int MONSTERS_GetModeMissile(D2UnitStrc* pUnit, int nMode);   // 0x0000000140250150
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nStat, StatRecord* pRecord);   // 0x000000014020BB70
D2UnitStrc* sub_0000000140363A40(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int n7, int n8, int nX, int nY, int nFlags);   // 0x0000000140363A40
void MONSTERMODE_FireMissileVolley(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x0000000140388FD0

#define D2_Max(a, b) ((a) > (b) ? (a) : (b))
#define D2_Min(a, b) ((a) < (b) ? (a) : (b))

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    if (!pUnit)
        return tStyle;
    if (pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

__forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int GetSkillBonus(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    unsigned int nDifficulty = GetStyle(pGame, pUnit).nFirst;
    D2DataTablesStrc* pTables = GetDataTables(pGame->nItemsTxtVersion);
    int nIndex = D2_Max(nDifficulty, 0);
    nIndex = D2_Min(nIndex, static_cast<int>(pTables->nDifficultyLevelsTxtRecordCount) - 1);
    return pTables->pDifficultyLevelsTxt[nIndex].nMonsterSkillBonus;
}
inline int STATLIST_GetUnitLevel(D2UnitStrc* pUnit)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, 12);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, 12 << 16, pRecord);
}

// Fires the missile of a monster's mode; three of them don't carry the flag at 0x1B4.
// 0x0000000140389370
int sub_0000000140389370(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode)
{
    if (!pUnit)
        return 0;
    const int nMissileId = MONSTERS_GetModeMissile(pUnit, nMode);
    if (nMissileId < 0)
        return 0;
    int nLevel = GetSkillBonus(pGame, pUnit) + 1;
    if (pUnit->dwFlags & 0x200)
        nLevel = STATLIST_GetUnitLevel(pUnit);
    D2UnitStrc* pMissile = sub_0000000140363A40(pGame, nMissileId, pUnit, 0, nLevel, pUnit->dwOwnerGUID, 0, 0, 0, 0, 1);
    if (pMissile)
    {
        if (nMissileId != 238 && nMissileId != 239 && nMissileId != 406)
            pMissile->unk0x1B4 = 1;
        MONSTERMODE_FireMissileVolley(pGame, pUnit, nMissileId);
    }
    return 1;
}
