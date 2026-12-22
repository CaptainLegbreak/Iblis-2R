#include "D2Assert.h"
typedef unsigned char uint8_t;

// Its body, in the unit because link-time code generation knew which registers it leaves alone.
namespace
{
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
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
    unsigned char nVersion;  // 0x106
    char pad107;
    int nValue;              // 0x108
};

// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
__declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nVersion;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}
}
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct Record_1402ADBC0
{
    int aValues[12];                        // 0x00: armour class, then to hit; three difficulties each, then the second set
};
struct Unit
{
    char aUnk000[0x88];                     // 0x000
    StatList* pStats;                       // 0x088
    char aUnk090[0x12D];                    // 0x090
    uint8_t nVersion;                       // 0x1BD
};
struct D2UnitStrc;

struct D2DataTablesStrc
{
    char aUnk0000[0x1180];                  // 0x0000
    unsigned long long nLevels;             // 0x1180
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
Record_1402ADBC0* sub_00000001402ADBC0(uint8_t nVersion, int nIndex);   // 0x00000001402ADBC0
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount);   // 0x00000001402544F0

enum { STAT_LEVEL = 0x0C, STAT_TOHIT = 0x13, STAT_ARMORCLASS = 0x1F };
#define D2_Min(a, b) ((a) < (b) ? (a) : (b))
#define D2_Max(a, b) ((a) > (b) ? (a) : (b))
#define D2_Clamp(a, nMin, nMax) D2_Min(D2_Max(a, nMin), nMax)

inline int Min(const int& a, const int& b) { return b < a ? b : a; }
inline int Max(const int& a, const int& b) { return a < b ? b : a; }
inline unsigned long long ClampDifficulty(uint8_t n)
{
    return D2_Clamp(n, 0, 2);
}
inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, pRecord);
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

// Sets a summoned unit's level (from its owner's when none is given) and adds the level's armour class and to hit.
// 0x000000014045D090
int sub_000000014045D090(Defaults_140377340* pGame, Unit* pOwner, Unit* pUnit, int nLevel, int nBonus)
{
    union { Style_140377340 tStyle; int n[3]; }; tStyle = sub_0000000140377340(pGame, (Unit_140377340*)pOwner);
    if (nLevel <= 0)
    {
        nLevel = GetStat(pOwner, STAT_LEVEL);
        int nNew = 3 * nLevel / 4;
        nNew += nBonus;
        nNew = D2_Max(nNew, 1);
        nLevel = D2_Min(nNew, nLevel);
    }
    if (nLevel)
        sub_0000000140254410(pUnit, STAT_LEVEL, nLevel, 0);

    const uint8_t nVersion = pGame->nVersion;
    const int nMaxLevel = (int)DATATBLS_GetDataTables(nVersion)->nLevels - 1;
    Record_1402ADBC0* pRecord = sub_00000001402ADBC0(nVersion, D2_Min(nLevel, nMaxLevel));
    if (!pRecord)
        return 0;

    const unsigned long long nDifficulty = D2_Max(tStyle.nFirst, 0) < 2 ? D2_Max((unsigned long long)tStyle.nFirst, 0) : 2;
    unsigned long long nArmor;
    unsigned long long nToHit;
    if (!tStyle.nThird && !tStyle.nValue)
    {
        nArmor = 0;
        nToHit = 6;
    }
    else
    {
        nArmor = 3;
        nToHit = 9;
    }
    sub_00000001402544F0((D2UnitStrc*)pUnit, STAT_ARMORCLASS, pRecord->aValues[nArmor + nDifficulty]);
    sub_00000001402544F0((D2UnitStrc*)pUnit, STAT_TOHIT, pRecord->aValues[nToHit + nDifficulty]);
    return 1;
}
