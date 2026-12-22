#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14006CAE0
{
    char aUnk00[0x32];
    short nMeleeLinked;                     // 0x32
    char aUnk34[0x1FC - 0x34];
};

struct D2DataTablesStrc
{
    char unk0x00[0xF90];
    Record_14006CAE0* pRecords_1368;        // 0xF90
    int nRecords_1368;                      // 0xF98
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    uint8_t nVersion;                       // 0x1BD
};

Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0
int sub_0000000140282B00(D2UnitStrc* pUnit);   // 0x0000000140282B00
int sub_00000001402CACE0(D2UnitStrc* first, D2UnitStrc* second);   // 0x00000001402CACE0
struct Unit;
int sub_0000000140282EB0(Unit*, Unit*, int);   // 0x0000000140282EB0

// The base class of a monster: its own class when it has no base. -1 when out of range.
inline int GetBaseMonster(D2UnitStrc* pUnit, uint8_t nVersion)
{
    int nClass = pUnit->dwClassId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nClass);
    if (pRecord)
        nClass = pRecord->nMeleeLinked;
    if (nClass < 0)
        return nClass;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nClass >= g_aDataTables[nVersion].pDataTables->nRecords_1368)
        return -1;
    return nClass;
}

// Whether two units are in melee range of each other; tells how far away the first one reaches.
// 0x0000000140283680
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nRangeBonus, int* pRange)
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
                *pRange = sub_0000000140282B00(pUnit) + 8;
            {
                int nDistance = sub_00000001402CACE0(pUnit, pTarget);
                if (sub_0000000140282B00(pUnit) + 8 > nDistance)
                    return 1;
            }
            break;
        }
    }
    int nRange = sub_0000000140282B00(pUnit) + nRangeBonus + 1;
    int nDistance = sub_00000001402CACE0(pUnit, pTarget);
    if (pRange)
        *pRange = nRange;
    if (nDistance > 0)
    {
        if (nRange < nDistance)
            return 0;
        return sub_0000000140282EB0((Unit*)pUnit, (Unit*)pTarget, 0x804) == 0;
    }
    return 1;
}
