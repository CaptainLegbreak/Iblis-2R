#include "D2Assert.h"

typedef unsigned char uint8_t;

struct StatList;
struct StatRecord;
struct D2ClientStrc
{
    char unk0x000[0x68C];
    int nLostExperience;                    // 0x68C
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
    char unk0x0000[0x14F8];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x14F8
    int nDifficultyLevelsTxtRecordCount;    // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Style_1402C75D0
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    unsigned char nThird;                   // 0x02
    int nValue;                             // 0x04
    int nExtra;                             // 0x08
};

struct Block_1402C75D0
{
    int aHeader[8];
    Style_1402C75D0 tStyle;  // 0x20
    int aRest[5];
};

struct Data_1402C75D0
{
    char pad0[0x58];
    union { Block_1402C75D0 tBlock; struct { char pad58[0x18]; unsigned char nFlags; }; };
};

struct Unit_1402C75D0
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_1402C75D0* pData;   // 0x10
};

struct Defaults_1402C75D0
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

__forceinline bool HasOwnStyle(Unit_1402C75D0* pUnit)
{
    return pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4);
}

// The game's difficulty, or a monster's own when its data has flag 4 set.
__forceinline uint8_t GetDifficulty(Defaults_1402C75D0* pDefaults, Unit_1402C75D0* pUnit)
{
    Style_1402C75D0 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    if (HasOwnStyle(pUnit))
    {
        Block_1402C75D0 tBlock = pUnit->pData->tBlock;
        tStyle = tBlock.tStyle;
    }
    return tStyle.nFirst;
}

StatRecord* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
unsigned sub_00000001401FBE40(unsigned char version, int cls, int level);   // 0x00000001401FBE40
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0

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
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) + nLayer, pRecord);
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
// 0x00000001402C75D0
void sub_00000001402C75D0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const uint8_t nDifficulty = GetDifficulty(reinterpret_cast<Defaults_1402C75D0*>(pGame), reinterpret_cast<Unit_1402C75D0*>(pUnit));
    D2DifficultyLevelsTxt* pDifficulty = GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty);
    if (!pUnit)
        return;
    const int nClass = pUnit->dwClassId;
    const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    if (nLevel <= 1)
        return;
    const unsigned int nLow = sub_00000001401FBE40(pGame->nItemsTxtVersion, nClass, nLevel - 1);
    const unsigned int nHigh = sub_00000001401FBE40(pGame->nItemsTxtVersion, nClass, nLevel);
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
