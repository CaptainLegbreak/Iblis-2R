#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct Level
{
    char p000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char p00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    RoomData* data;                         // 0x18
};
struct D2MonStatsTxt
{
    char p00[0x87];
    bool bNoRatio;                          // 0x87
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonStatsTxt;            // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct D2MonRegDataStrc
{
    char p000[0x2E8];
    bool bDesecrated;                       // 0x2E8
    char p2E9[0x13];
    int nPlayers;                           // 0x2FC
};
struct DesecratedLevel
{
    int nLevelId;                           // 0x00
    char p04[0xC];
};
struct D2GameStrc
{
    char p0000[0x101];
    unsigned char nGameType;                // 0x101
    char p0102[2];
    unsigned char nSlot;                    // 0x104
    char p0105[1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p0107[0xC9];
    D2MonRegDataStrc* pMonReg[0xACA];       // 0x1D0
    DesecratedLevel* pLevels;               // 0x5820
    unsigned long long nLevels;             // 0x5828
};
struct D2DifficultyLevelsTxt
{
    char p00[0xC];
    int nMonsterSkillBonus;                 // 0x0C
    char p10[0x74];
};
struct D2DataTablesStrc
{
    char p0000[0x14F8];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;  // 0x14F8
    int nDifficultyLevelsTxtRecordCount;    // 0x1500
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// The scaling of a monster for the number of players.
struct D2DifficultyRatioStrc
{
    int nHitPoints;                         // 0x00
    int nExperience;                        // 0x04
    int nSkillBonus;                        // 0x08
    int nDifficulty;                        // 0x0C
    int nPlayers;                           // 0x10
};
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
    int aRest[11];                          // 0x0C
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

extern int g_0000000141DEE974;   // 0x0000000141DEE974
const int gnRatios[9] = { 0, 0, 50, 100, 150, 200, 250, 300, 350 };   // 0x0000000141646180
const int gnExperienceRatios[9] = { 0, 0, 50, 100, 150, 200, 250, 300, 350 };   // 0x0000000141646180

bool sub_0000000140250240(D2UnitStrc* pUnit);   // 0x0000000140250240
// iblis: differs the same object under the type this unit uses
void sub_000000014032D800(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800
void sub_00000001402C7260(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pCount);   // 0x00000001402C7260
// iblis: differs the same object under the type this unit uses

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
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

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    (nVersion >= 1 && nVersion <= 3) || (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nSlot)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    nSlot = nSlot > 0 ? nSlot : 0;
    const int nMax = pDataTables->nDifficultyLevelsTxtRecordCount - 1;
    nSlot = nSlot < nMax ? nSlot : nMax;
    return &pDataTables->pDifficultyLevelsTxt[nSlot];
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->level->id;
}
inline D2MonStatsTxt* MONSTERS_GetMonStatsTxt(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pMonStatsTxt;
}
__forceinline int GAME_GetPlayerCount(D2GameStrc* pGame)
{
    int nPlayers = 0;
    sub_000000014032D800(pGame, sub_00000001402C7260, &nPlayers);
    switch (pGame->nGameType)
    {
    case 1:
    case 2:
    case 3:
        if (g_0000000141DEE974 > nPlayers)
            return g_0000000141DEE974;
        break;
    }
    return nPlayers;
}
inline bool ANY_Of(DesecratedLevel* pFirst, DesecratedLevel* pLast, int nLevelId)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nLevelId == nLevelId)
            return true;
    }
    return false;
}
inline bool GAME_IsLevelDesecrated(D2GameStrc* pGame, int nLevelId)
{
    D2MonRegDataStrc* pRegion = pGame->pMonReg[nLevelId];
    if (!pRegion)
        return false;
    bool bInArray = ANY_Of(pGame->pLevels, pGame->pLevels + pGame->nLevels, nLevelId);
    bool bRegion = pRegion->bDesecrated;
    if (bInArray != bRegion)
        return false;
    return bInArray;
}
inline int GAME_GetDesecratedPlayerCount(D2GameStrc* pGame, int nLevelId)
{
    if (GAME_IsLevelDesecrated(pGame, nLevelId))
    {
        D2MonRegDataStrc* pRegion = pGame->pMonReg[nLevelId];
        return pRegion->nPlayers;
    }
    else
        return GAME_GetPlayerCount(pGame);
}
inline const int& MaxOf(const int& a, const int& b) { return a > b ? a : b; }
inline int GetHitPointRatio(int nPlayers)
{
    if (nPlayers < 9)
        return gnRatios[nPlayers];
    else
        return gnRatios[8] + (nPlayers - 9) * 50;
}
inline int GetExperienceRatio(int nPlayers)
{
    if (nPlayers < 9)
        return gnExperienceRatios[nPlayers];
    else
        return gnExperienceRatios[8] + (nPlayers - 9) * 10;
}

// How much a monster gains from the number of players and the difficulty.
// 0x000000014035F3C0
void sub_000000014035F3C0(D2GameStrc* pGame, D2DifficultyRatioStrc* pRatio, D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit)
{
    if (!pRatio)
        return;
    memset(pRatio, 0, sizeof(*pRatio));
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    D2MonStatsTxt* pTxt = MONSTERS_GetMonStatsTxt(pUnit);
    if (!pTxt)
        return;
    if (!pTxt->bNoRatio)
    {
        int nPlayers = GAME_GetPlayerCount(pGame);
        if (sub_0000000140250240(pUnit))
        {
            int nDesecrated = GAME_GetDesecratedPlayerCount(pGame, DUNGEON_GetLevelIdFromRoom(pRoom));
            nPlayers = MaxOf(nPlayers, nDesecrated);
        }
        nPlayers = nPlayers < 1 ? 1 : nPlayers;
        pRatio->nHitPoints = GetHitPointRatio(nPlayers);
        pRatio->nExperience = GetExperienceRatio(nPlayers);
        pRatio->nPlayers = nPlayers;
    }
    else
        pRatio->nPlayers = 1;
    Style_140377340 tStyle = GetStyle(pGame, pUnit);
    unsigned char nDifficulty = tStyle.nFirst;
    if (nDifficulty >= 3)
        nDifficulty = 2;
    D2DifficultyLevelsTxt* pLevels = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty);
    pRatio->nSkillBonus = pLevels->nMonsterSkillBonus;
    pRatio->nDifficulty = nDifficulty;
}
