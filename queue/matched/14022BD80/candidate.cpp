// Returns an item's stat 0xC2 (layer 0) from its stat list, or 0 when it has no stat list or no record for the stat.
// Asserts on a missing item or a unit that is not an item.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct StatList;
struct StatRecord;
struct Record_1400DD5D0;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x88 - 0x08];
    StatList* stats;                        // 0x88
    char unk0x90[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};

Record_1400DD5D0* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);   // 0x000000014020BB70

inline int GetUnitStat_14022BD80(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = (StatRecord*)sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) | nLayer, pRecord);
}

// 0x000000014022BD80
int sub_000000014022BD80(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    return GetUnitStat_14022BD80(pItem, 0xC2, 0);
}
