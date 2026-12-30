#include "D2Assert.h"

typedef unsigned char uint8_t;

namespace callee_1400DD5D0
{

struct StatRecord
{
    char aData[0x144];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1258];
    StatRecord* pRecords_1368;                    // 0x1290
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// In the unit, because link-time code generation knew which registers it uses.
// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400DD5D0
static __declspec(noinline) StatRecord* sub_00000001400DD5D0(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1368)
            return &pDataTables->pRecords_1368[nId];
    }
    return nullptr;
}
}
using callee_1400DD5D0::StatRecord;

struct StatList;

struct D2GameStrc;
struct Unit
{
    unsigned int nType;                     // 0x00
    unsigned int nClassId;                  // 0x04
    char aUnknown08[0x80];
    StatList* pStatList;                    // 0x88
    char aUnknown90[0x12D];
    uint8_t nVersion;                       // 0x1BD
};

struct D2GameStrc
{
    char aUnknown00[0x106];
    uint8_t nVersion;                       // 0x106
};


struct UnitRecord
{
    char aUnknown00[0x30];
    unsigned char nStrength;                // 0x30
    unsigned char nDexterity;               // 0x31
    unsigned char nEnergy;                  // 0x32
    unsigned char nVitality;                // 0x33
};

UnitRecord* sub_000000014006E750(uint8_t nVersion, int nClass);         // 0x000000014006E750
int GetBase(StatList* pList, int nStat, StatRecord* pRecord);                    // 0x000000014020BB00
void sub_000000014020E6B0(Unit* pUnit, int nStat, int nValue);                   // 0x000000014020E6B0
void UNITROOM_RefreshUnit(Unit* pUnit);                                          // 0x0000000140262540
void sub_0000000140360400(Unit* pUnit, int nPoints);                             // 0x0000000140360400
void PLAYERSTATS_AddVitalityPoints(Unit* pUnit, int nPoints);                    // 0x0000000140360550

enum { STAT_STRENGTH = 0, STAT_ENERGY = 1, STAT_DEXTERITY = 2, STAT_VITALITY = 3, STAT_STATPTS = 4 };

__forceinline StatRecord* GetStatRecord(uint8_t nVersion, int nStat) { return callee_1400DD5D0::sub_00000001400DD5D0(nVersion, nStat); }
__forceinline int STATLIST_GetUnitBaseStat(Unit* pUnit, int nStat, int nLayer)
{
    StatRecord* pRecord = GetStatRecord(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    StatList* pList = pUnit->pStatList;
    if (!pList)
        return 0;
    return GetBase(pList, nStat << 16 | nLayer, pRecord);
}

__forceinline void PLAYERSTATS_SpendStatPointsOnStrength(Unit* pUnit, int nPoints)
{
    if (nPoints)
    {
        sub_000000014020E6B0(pUnit, STAT_STATPTS, -nPoints);
        sub_000000014020E6B0(pUnit, STAT_STRENGTH, nPoints);
        UNITROOM_RefreshUnit(pUnit);
    }
}

__forceinline void PLAYERSTATS_SpendStatPointsOnDexterity(Unit* pUnit, int nPoints)
{
    if (nPoints)
    {
        sub_000000014020E6B0(pUnit, STAT_STATPTS, -nPoints);
        sub_000000014020E6B0(pUnit, STAT_DEXTERITY, nPoints);
        UNITROOM_RefreshUnit(pUnit);
    }
}

// PLAYERSTATS_ResetToBaseStats: moves the points spent on the four stats back, down to the class's starting values.
// 0x0000000140360910
void sub_0000000140360910(D2GameStrc* pGame, Unit* pUnit)
{
    if (!pUnit || pUnit->nType != 0)
        return;

    const UnitRecord* pStats = sub_000000014006E750(pGame->nVersion, pUnit->nClassId);
    if (!pStats)
        return;

    PLAYERSTATS_SpendStatPointsOnStrength(pUnit, pStats->nStrength - STATLIST_GetUnitBaseStat(pUnit, STAT_STRENGTH, 0));
    sub_0000000140360400(pUnit, pStats->nEnergy - STATLIST_GetUnitBaseStat(pUnit, STAT_ENERGY, 0));
    PLAYERSTATS_SpendStatPointsOnDexterity(pUnit, pStats->nDexterity - STATLIST_GetUnitBaseStat(pUnit, STAT_DEXTERITY, 0));
    PLAYERSTATS_AddVitalityPoints(pUnit, pStats->nVitality - STATLIST_GetUnitBaseStat(pUnit, STAT_VITALITY, 0));
}
