#include "D2Assert.h"
typedef unsigned char uint8_t;
struct Record_14006CAE0 { char pad00[0x32]; short nBaseId; char pad34[0x1C8]; };
struct Stats { char p[0x1C]; int flags; char p20[0xB30 - 0x20]; unsigned states[1]; };
struct Unit { int type, classId, id, mode; char p10[0x78]; Stats* stats; char p90[0x94]; unsigned flags; char p128[0x95]; uint8_t version; };
struct Tables { char p[0x2D0]; int stateCount; char p2D4[0xF98 - 0x2D4]; int monsterCount; };
struct D2DataTablesSlotStrc { Tables* pDataTables; void* unused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0
int STATLIST_GetUnitAlignment(Unit* pUnit);   // 0x0000000140255080

inline Tables* Data(uint8_t v) { D2_ASSERT(v >= 1 && v <= 3); return g_aDataTables[v].pDataTables; }
inline uint8_t GetVersion(Unit* pUnit) { if (!pUnit) return 0; return pUnit->version; }
inline int GetBaseId(Unit* pUnit)
{
    int nId = pUnit->classId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->version, nId);
    if (pRecord)
        return pRecord->nBaseId;
    return nId;
}
inline short CheckId(uint8_t nVersion, int nId)
{
    if (nId < 0 || nId >= Data(nVersion)->monsterCount)
        return -1;
    return nId;
}
inline bool HasState(Unit* pUnit, int nState)
{
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        if (nState < Data(pUnit->version)->stateCount && pUnit->stats && pUnit->stats->flags < 0)
            if (pUnit->stats->states[nState >> 5] & (1 << (nState & 31)))
                return true;
        break;
    }
    return false;
}

// Whether pTarget is a living monster the skill may pick: not flagged out, not base monster 546 or 551, without state 110.
// 0x0000000140464220
int sub_0000000140464220(Unit* pUnit, Unit* pTarget)
{
    if (!pTarget || pTarget->type != 1 || (pTarget->flags & 0x10000) || pTarget->mode == 0 || pTarget->mode == 12)
        return 0;
    int nBaseId = GetBaseId(pTarget);
    switch (CheckId(GetVersion(pUnit), nBaseId))
    {
    case 546:
    case 551:
        return 0;
    }
    if (HasState(pTarget, 110))
        return 0;
    if (STATLIST_GetUnitAlignment(pTarget) == 2)
        return 0;
    return 1;
}
