#include "D2Assert.h"

typedef unsigned char uint8_t;

struct StatList;
struct StatRecord;
struct D2ClientStrc
{
    char unk0x000[0x6BC];
    int nLostExperience;                    // 0x6BC
};

struct D2PlayerDataStrc
{
    char unk0x000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* stats;                        // 0x088
    char unk0x090[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};

struct D2GameStrc
{
    char unk0x000[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2DifficultyLevelsTxt
{
    char unk0x00[8];
    int nDeathExpPenalty;                   // 0x08
    char unk0x0C[0x84 - 0x0C];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1518];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340*,Unit_140377340*);   // 0x0000000140377340
// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

StatRecord* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
unsigned sub_0000000140241190(unsigned char version, int cls, int level);   // 0x0000000140241190
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410

inline D2DataTablesStrc* GetTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int ClampDifficulty(int nDifficulty, D2DataTablesStrc* pTables)
{
    int n = nDifficulty > 0 ? nDifficulty : 0;
    return n < pTables->nDifficultyLevelsTxtRecordCount - 1 ? n : pTables->nDifficultyLevelsTxtRecordCount - 1;
}

inline D2DifficultyLevelsTxt* GetDifficultyLevelsTxtRecord(uint8_t nVersion, int nDifficulty)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    return &pTables->pDifficultyLevelsTxt[ClampDifficulty(nDifficulty, pTables)];
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) + nLayer, pRecord);
}

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : nullptr;
}

inline void SetLostExperience(D2ClientStrc* pClient, int nLost)
{
    D2_ASSERT(nLost >= 0);
    pClient->nLostExperience = nLost;
}

// Takes the experience a death costs from a player, never below the start of the level, and keeps the amount for the corpse.
// 0x0000000140310640
void sub_0000000140310640(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const uint8_t nDifficulty = sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(pGame), reinterpret_cast<Unit_140377340*>(pUnit)).nFirst;
    D2DifficultyLevelsTxt* pDifficulty = GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty);
    if (!pUnit)
        return;
    const int nClass = pUnit->dwClassId;
    const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    if (nLevel <= 1)
        return;
    const unsigned int nLow = sub_0000000140241190(pGame->nItemsTxtVersion, nClass, nLevel - 1);
    const unsigned int nHigh = sub_0000000140241190(pGame->nItemsTxtVersion, nClass, nLevel);
    const unsigned int nRange = nHigh - nLow;
    unsigned int nNew = STATLIST_UnitGetStatValue(pUnit, 13, 0);
    int nLost = nRange * pDifficulty->nDeathExpPenalty / 100;
    if (!nLost)
        return;
    nNew -= nLost;
    if (nNew <= nLow)
    {
        nLost = nLost - nLow + nNew;
        if (static_cast<int>(nLost) < 0)
            nLost = 0;
        nNew = nLow;
    }
    SetLostExperience(GetClient(pUnit), nLost);
    STATLIST_SetUnitStat(pUnit, 13, nNew, 0);
}
