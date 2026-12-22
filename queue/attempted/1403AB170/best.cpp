#include "D2Assert.h"

struct Game_14041B130;
struct Unit_14041B130;
struct Unit_1403102D0;
void sub_00000001403102D0(void* pGame, Unit_1403102D0* pUnit, int* pCount);   // 0x00000001403102D0
void sub_0000000140378EF0(Game_14041B130* pGame, void (*pfnCallback)(Game_14041B130*, Unit_14041B130*, Unit_14041B130*), Unit_14041B130* pUnit);   // 0x0000000140378EF0

struct Zone_1403AB170
{
    char unk0x000[0x2F1];
    bool bActive;                           // 0x2F1
    char unk0x2F2[0x32C - 0x2F2];
    int nPlayers;                           // 0x32C
};
struct Defaults_140377340
{
    char unk0x000[0x101];
    unsigned char nType;                    // 0x101
    char unk0x102[0x106 - 0x102];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x1D0 - 0x107];
    Zone_1403AB170* apZones[1];             // 0x1D0
};
struct Level_1403AB170
{
    char unk0x000[0x1F8];
    int nId;                                // 0x1F8
};
struct RoomData_1403AB170
{
    char unk0x00[0x90];
    Level_1403AB170* pLevel;                // 0x90
};
struct Room_1403AB170
{
    char unk0x00[0x18];
    RoomData_1403AB170* pData;              // 0x18
};
struct MonStats_1403AB170
{
    char unk0x00[0x87];
    unsigned char bNoRatio;                 // 0x87
};
struct MonsterData_1403AB170
{
    MonStats_1403AB170* pMonStats;          // 0x00
};
struct Unit_140377340
{
    int nType;                              // 0x00
    char unk0x04[0x10 - 0x04];
    MonsterData_1403AB170* pMonsterData;    // 0x10
};
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit);   // 0x0000000140377340
struct Unit_0000000140297EA0;
bool sub_0000000140297EA0(Unit_0000000140297EA0* pUnit);   // 0x0000000140297EA0
extern int g_0000000141EDBBDC;   // 0x0000000141EDBBDC
static const int g_0000000141732A08[9] = { 100, 100, 150, 200, 250, 300, 350, 400, 450 };   // 0x0000000141732A08

struct Difficulty_1403AB170
{
    char unk0x00[0x0C];
    int nMonsterSkillBonus;                 // 0x0C
    char unk0x10[0x84 - 0x10];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1518];
    Difficulty_1403AB170* pDifficulties;    // 0x1518
    unsigned long long nDifficulties;       // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct PlayerCountBonus_1403AB170
{
    int nHP;                                // 0x00
    int nExperience;                        // 0x04
    int nMonsterSkillBonus;                 // 0x08
    int nDifficulty;                        // 0x0C
    int nPlayerCount;                       // 0x10
};

template <class T> inline T Max(T a, T b) { return a > b ? a : b; }
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }

inline int Larger(int a, int b) { return a > b ? a : b; }
inline int AtLeast(int a, int b) { return a < b ? b : a; }

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline Difficulty_1403AB170* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nDifficulty)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    int n = nDifficulty > 0 ? nDifficulty : 0;
    n = Min(n, (int)pTables->nDifficulties - 1);
    return &pTables->pDifficulties[n];
}
inline int CountPlayers(Defaults_140377340* pGame)
{
    int nCount = 0;
    sub_0000000140378EF0(reinterpret_cast<Game_14041B130*>(pGame), reinterpret_cast<void (*)(Game_14041B130*, Unit_14041B130*, Unit_14041B130*)>(sub_00000001403102D0), reinterpret_cast<Unit_14041B130*>(&nCount));
    switch (pGame->nType)
    {
    case 1:
    case 2:
    case 3:
        if (g_0000000141EDBBDC > nCount)
            return g_0000000141EDBBDC;
    }
    return nCount;
}
inline int CountZonePlayers(Defaults_140377340* pGame, Room_1403AB170* pRoom, Unit_140377340* pMonster)
{
    const bool bZoned = sub_0000000140297EA0(reinterpret_cast<Unit_0000000140297EA0*>(pMonster));
    int nLevelId;
    if (!pRoom)
        nLevelId = 0;
    else
        nLevelId = pRoom->pData->pLevel->nId;
    Zone_1403AB170* pZone = pGame->apZones[nLevelId];
    if (pZone && bZoned && pZone->bActive)
        return pZone->nPlayers;
    return 0;
}

// D2GAME_GetPlayerCountBonus: how much stronger a monster gets with the number of players.
// 0x00000001403AB170
void sub_00000001403AB170(Defaults_140377340* pGame, PlayerCountBonus_1403AB170* pBonus, Room_1403AB170* pRoom, Unit_140377340* pMonster)
{
    if (!pBonus)
        return;
    *pBonus = PlayerCountBonus_1403AB170();
    if (pMonster && pMonster->nType == 1 && pMonster->pMonsterData && pMonster->pMonsterData->pMonStats)
    {
        int nPlayers;
        if (!pMonster->pMonsterData->pMonStats->bNoRatio)
        {
            const int nCount = CountPlayers(pGame);
            nPlayers = AtLeast(Larger(nCount, CountZonePlayers(pGame, pRoom, pMonster)), 1);
            if (nPlayers < 9)
            {
                pBonus->nHP = g_0000000141732A08[nPlayers];
                pBonus->nExperience = g_0000000141732A08[nPlayers];
            }
            else
            {
                const int nHP = 50 * (nPlayers - 2);
                const int nExperience = 10 * (nPlayers + 26);
                pBonus->nExperience = nExperience;
                pBonus->nHP = nHP;
            }
        }
        else
            nPlayers = 1;
        pBonus->nPlayerCount = nPlayers;
        const unsigned char nFirst = sub_0000000140377340(pGame, pMonster).nFirst;
        const unsigned char nDifficulty = nFirst >= 3 ? 2 : nFirst;
        pBonus->nMonsterSkillBonus = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty)->nMonsterSkillBonus;
        pBonus->nDifficulty = nDifficulty;
    }
}
