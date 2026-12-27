#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400670E0
{
    char aUnk00[0x32];
    short nBaseId;                     // 0x32
    char aUnk34[0x1FC - 0x34];
};

struct D2DataTablesStrc
{
    char unk0x00[0xF58];
    Record_1400670E0* pRecords_F58;        // 0xF58
    int nRecords_F58;                      // 0xF60
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    uint8_t nVersion;                       // 0x1BD
};

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
int UNITS_GetMeleeRange(D2UnitStrc* pUnit);   // 0x000000014023BB60
int sub_00000001402817F0(D2UnitStrc* first, D2UnitStrc* second);   // 0x00000001402817F0
struct Unit;
int sub_000000014023BF10(Unit*, Unit*, int);   // 0x000000014023BF10

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// The base class of a monster: its own class when it has no base. -1 when out of range.
inline int GetBaseMonster(D2UnitStrc* pUnit, uint8_t nVersion)
{
    int nClass = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, nClass);
    if (pRecord)
        nClass = pRecord->nBaseId;
    if (nClass >= 0 && nClass < DATATBLS_GetDataTables(nVersion)->nRecords_F58)
        return nClass;
    return -1;
}

// Whether two units are in melee range of each other; tells how far away the first one reaches.
// 0x000000014023C6E0
int sub_000000014023C6E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nRangeBonus, int* pRange)
{
    if (!pTarget || !pUnit)
        return 0;
    const uint8_t nVersion = pUnit->nVersion;
    if (pTarget->dwUnitType == 1)
    {
        switch ((short)GetBaseMonster(pTarget, nVersion))
        {
        case 258:
        case 261:
            if (pRange)
                *pRange = UNITS_GetMeleeRange(pUnit) + 8;
            {
                int nDistance = sub_00000001402817F0(pUnit, pTarget);
                if (UNITS_GetMeleeRange(pUnit) + 8 > nDistance)
                    return 1;
            }
            break;
        }
    }
    int nRange = UNITS_GetMeleeRange(pUnit) + nRangeBonus + 1;
    int nDistance = sub_00000001402817F0(pUnit, pTarget);
    if (pRange)
        *pRange = nRange;
    if (nDistance > 0 && nRange < nDistance)
        return 0;
    if (nDistance <= 0)
        return 1;
    return sub_000000014023BF10((Unit*)pUnit, (Unit*)pTarget, 0x804) == 0;
}
