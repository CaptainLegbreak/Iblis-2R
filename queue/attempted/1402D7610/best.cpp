#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14008A1A0
{
    char unk0x00[0x30];
    int nCount30;                             // 0x30
    char unk0x34[0x15C - 0x34];
};

struct Record_140214DE0
{
    char unk0x00[0x80];
    int nValueA;                           // 0x80
    char unk0x84[0x13A - 0x84];
    uint8_t nFlag13A;                       // 0x13A
    char unk0x13B[0x1C0 - 0x13B];
};

struct UnitData_1402D7610
{
    int nType;                              // 0x00
    char unk0x04[0x30];
    union
    {
        int nId;                            // 0x34
        unsigned short wId;                 // 0x34
    };
};

struct Unit_1402D7610
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x08];
    UnitData_1402D7610* pData;              // 0x10
    char unk0x18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_1402D7610
{
    int nValue;                             // 0x00
    uint8_t nFlag;                          // 0x04
};

Record_14008A1A0* sub_000000014008A1A0(uint8_t nVersion, int nId); // 0x000000014008A1A0
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex); // 0x0000000140214DE0

inline Record_140214DE0* UNITS_GetMonStatsRecord(Unit_1402D7610* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 4);
    return sub_0000000140214DE0(pUnit->nVersion, pUnit->dwClassId);
}

inline UnitData_1402D7610* UNITS_GetItemData(Unit_1402D7610* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 4);
    D2_ASSERT(pUnit->pData);
    return pUnit->pData;
}

// Appends the unit's id to the id list when its owner record has entries, then appends its value and flag
// to the entry list when its record has the flag set.
// 0x00000001402D7610
void sub_00000001402D7610(Unit_1402D7610* pUnit, unsigned short* pIds, unsigned long long* pIdCount,
                          Entry_1402D7610* pEntries, unsigned long long* pEntryCount)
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
            Record_14008A1A0* pOwner = sub_000000014008A1A0(nVersion, pUnit->pData->nId);
            if (pOwner && pOwner->nCount30 > 0)
            {
                pIds[*pIdCount] = UNITS_GetItemData(pUnit)->wId;
                ++*pIdCount;
            }
        }
        nClassId = pUnit->dwClassId;
    }

    Record_140214DE0* pRecord = sub_0000000140214DE0(nVersion, nClassId);
    if (pRecord && pRecord->nFlag13A)
    {
        Record_140214DE0* pOwn = UNITS_GetMonStatsRecord(pUnit);
        int nValue;
        if (!pOwn)
            nValue = 0;
        else
            nValue = pOwn->nValueA;
        uint8_t nFlag = pRecord->nFlag13A;
        Entry_1402D7610* pEntry = &pEntries[(*pEntryCount)++];
        pEntry->nValue = nValue;
        pEntry->nFlag = nFlag;
    }
}
