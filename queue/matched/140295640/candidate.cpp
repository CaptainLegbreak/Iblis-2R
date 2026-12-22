#include "D2Assert.h"

struct StatRecord;
struct StatList
{
    char padding[0x1C];
    int flags;                              // 0x1C
    int state;                              // 0x20
    char gap24[0x44];
    StatList* previous;                     // 0x68
    char gap70[0x60];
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
    char padding[0x2D0];
    int nFlagCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

struct Record_1401B7560
{
    char pad00[0x190];
    int nCalc;                              // 0x190
};
Record_1401B7560* sub_000000014006CD90(unsigned char, int); // 0x000000014006CD90
struct Record_1400F94C0 { char data[0x144]; };
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);         // 0x00000001400F94C0
int BaseStat(StatList*, int, StatRecord*); // 0x0000000140250EA0
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char, Object_1402019A0*, int, int, int); // 0x00000001402C1610

inline bool CheckState_140295640(Unit* pUnit, int nState)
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

inline StatList* GetStatListWithState_140295640(Unit* pUnit, int nState)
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

inline int GetBaseStat_140295640(StatList* pList, unsigned char nVersion, int nStat)
{
    auto record = sub_00000001400F94C0(nVersion, nStat);
    if (!record)
        return 0;
    return BaseStat(pList, nStat << 16, reinterpret_cast<StatRecord*>(record));
}

// The skill's calculated bonus scaled by stat 25 of the unit's state-42 stat list, in eighths; 0 without the state.
// 0x0000000140295640
int sub_0000000140295640(Unit* pUnit, int nSkillId, int nSkillLevel)
{
    unsigned char nVersion;
    if (!pUnit)
        nVersion = 0;
    else
        nVersion = pUnit->tableIndex;
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkillId);
    if (!pRecord || !pUnit || !CheckState_140295640(pUnit, 42))
        return 0;
    StatList* pList = GetStatListWithState_140295640(pUnit, 42);
    if (!pList)
        return 0;
    int nStat = GetBaseStat_140295640(pList, nVersion, 25);
    return sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pRecord->nCalc, nSkillId, nSkillLevel) * nStat / 8;
}
