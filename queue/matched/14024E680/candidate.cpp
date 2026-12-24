#include "D2Assert.h"

struct StatRecord;
struct StatList
{
    char padding[0x1C];
    int flags;                              // 0x1C
    int state;                              // 0x20
    char gap24[0x44];
    StatList* previous;                     // 0x68
    char gap70[0x20];
    StatList* last;                         // 0xD0
    StatList* lastDynamic;                  // 0xD8
    char gapE0[0xB30 - 0xE0];
    unsigned int StatFlags[2];              // 0xB30
};
struct Unit
{
    int type;
    char padding[0x84];
    StatList* stats;                        // 0x88
    char gap90[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char padding[0x298];
    int nFlagCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

struct Record_1401B7560
{
    char pad00[0x190];
    int nCalc;                              // 0x190
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x0000000140067390
struct Record_1400DD5D0 { char data[0x144]; };
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);         // 0x00000001400DD5D0
int BaseStat(StatList*, int, StatRecord*); // 0x000000014020BB00
struct Object_1401B5340;
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int); // 0x000000014028D240

inline bool CheckState_14024E680(Unit* pUnit, int nState)
{
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    unsigned char nVersion = pUnit->tableIndex;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nFlagCount > nState && pUnit->stats && pUnit->stats->flags < 0
        && (pUnit->stats->StatFlags[nState >> 5] & (1 << (nState & 31)));
}

inline StatList* GetStatListWithState_14024E680(Unit* pUnit, int nState)
{
    for (StatList* pList = pUnit->stats->last; pList; pList = pList->previous)
    {
        if (pList->state == nState)
            return pList;
    }
    for (StatList* pList = pUnit->stats->lastDynamic; pList; pList = pList->previous)
    {
        if (pList->state == nState)
            return pList;
    }
    return nullptr;
}

inline int GetBaseStat_14024E680(StatList* pList, unsigned char nVersion, int nStat)
{
    auto record = sub_00000001400DD5D0(nVersion, nStat);
    if (!record)
        return 0;
    return BaseStat(pList, nStat << 16, reinterpret_cast<StatRecord*>(record));
}

// The skill's calculated bonus scaled by stat 25 of the unit's state-42 stat list, in eighths; 0 without the state.
// 0x000000014024E680
int sub_000000014024E680(Unit* pUnit, int nSkillId, int nSkillLevel)
{
    unsigned char nVersion;
    if (!pUnit)
        nVersion = 0;
    else
        nVersion = pUnit->tableIndex;
    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pRecord || !pUnit || !CheckState_14024E680(pUnit, 42))
        return 0;
    StatList* pList = GetStatListWithState_14024E680(pUnit, 42);
    if (!pList)
        return 0;
    int nStat = GetBaseStat_14024E680(pList, nVersion, 25);
    return sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->nCalc, nSkillId, nSkillLevel) * nStat / 8;
}
