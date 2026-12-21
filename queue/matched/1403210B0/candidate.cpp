#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14009A910
{
    char unk0x00[0x30];
    int nCount30;                             // 0x30
    char unk0x34[0x15C - 0x34];
};

struct Record_14025BCE0
{
    char unk0x00[0x80];
    int nValueA;                           // 0x80
    char unk0x84[0x13A - 0x84];
    uint8_t nFlag13A;                       // 0x13A
    char unk0x13B[0x1C0 - 0x13B];
};

struct UnitData_1403210B0
{
    int nType;                              // 0x00
    char unk0x04[0x30];
    union
    {
        int nId;                            // 0x34
        unsigned short wId;                 // 0x34
    };
};

struct Unit_1403210B0
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x08];
    UnitData_1403210B0* pData;              // 0x10
    char unk0x18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_1403210B0
{
    int nValue;                             // 0x00
    uint8_t nFlag;                          // 0x04
};

Record_14009A910* sub_000000014009A910(uint8_t nVersion, int nId); // 0x000000014009A910
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex); // 0x000000014025BCE0

inline Record_14025BCE0* UNITS_GetMonStatsRecord(Unit_1403210B0* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 4);
    return sub_000000014025BCE0(pUnit->nVersion, pUnit->dwClassId);
}

inline UnitData_1403210B0* UNITS_GetItemData(Unit_1403210B0* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 4);
    D2_ASSERT(pUnit->pData);
    return pUnit->pData;
}

// Appends the unit's id to the id list when its owner record has entries, then appends its value and flag
// to the entry list when its record has the flag set.
// 0x00000001403210B0
void sub_00000001403210B0(Unit_1403210B0* pUnit, unsigned short* pIds, unsigned long long* pIdCount,
                          Entry_1403210B0* pEntries, unsigned long long* pEntryCount)
{
    uint8_t nVersion;
    uint32_t nClassId;
    if (!pUnit)
    {
        nVersion = 0;
        nClassId = (uint32_t)-1;
    }
    else
    {
        nVersion = pUnit->nVersion;
        if (pUnit->dwUnitType == 4 && pUnit->pData && pUnit->pData->nType == 7 && pUnit->pData->nId >= 0)
        {
            Record_14009A910* pOwner = sub_000000014009A910(nVersion, pUnit->pData->nId);
            if (pOwner && pOwner->nCount30 > 0)
            {
                pIds[*pIdCount] = UNITS_GetItemData(pUnit)->wId;
                ++*pIdCount;
            }
        }
        nClassId = pUnit->dwClassId;
    }

    Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nClassId);
    if (pRecord && pRecord->nFlag13A)
    {
        Record_14025BCE0* pOwn = UNITS_GetMonStatsRecord(pUnit);
        int nValue;
        if (!pOwn)
            nValue = 0;
        else
            nValue = pOwn->nValueA;
        uint8_t nFlag = pRecord->nFlag13A;
        Entry_1403210B0* pEntry = &pEntries[(*pEntryCount)++];
        pEntry->nValue = nValue;
        pEntry->nFlag = nFlag;
    }
}
