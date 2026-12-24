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

struct UnitData_1402D73A0
{
    int nType;                              // 0x00
    char unk0x04[0x30];
    union
    {
        int nId;                            // 0x34
        unsigned short wId;                 // 0x34
    };
};

struct Unit_1402D73A0
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x08];
    UnitData_1402D73A0* pData;              // 0x10
    char unk0x18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_1402D73A0
{
    int nValue;                             // 0x00
    uint8_t nFlag;                          // 0x04
};

Record_14008A1A0* sub_000000014008A1A0(uint8_t nVersion, int nId); // 0x000000014008A1A0
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex); // 0x0000000140214DE0

inline Record_140214DE0* UNITS_GetMonStatsRecord(Unit_1402D73A0* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 4);
    return sub_0000000140214DE0(pUnit->nVersion, pUnit->dwClassId);
}

inline UnitData_1402D73A0* UNITS_GetItemData(Unit_1402D73A0* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 4);
    D2_ASSERT(pUnit->pData);
    return pUnit->pData;
}

// The lists that a unit's id and entry are taken out of.
struct Lists_1402D73A0
{
    char unk0x0000[0x2364];
    Entry_1402D73A0 aEntries[0x31E];        // 0x2364
    char unk0x3C54[4];
    unsigned long long nEntryCount;         // 0x3C58
    unsigned short aIds[0x640];             // 0x3C60
    unsigned long long nIdCount;            // 0x48E0
};

// Takes the unit's id out of the id list when its owner record has entries, then takes its value and flag
// out of the entry list when its record has the flag set.
// 0x00000001402D73A0
void sub_00000001402D73A0(Lists_1402D73A0* pLists, Unit_1402D73A0* pUnit)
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
                const int nId = UNITS_GetItemData(pUnit)->nId;
                unsigned short* const pEnd = pLists->aIds + pLists->nIdCount;
                --pLists->nIdCount;
                unsigned short* p = pLists->aIds;
                for (; p != pEnd; ++p)
                {
                    if (*p == nId)
                        break;
                }
                unsigned short* pTo = p;
                for (; p != pEnd; ++p)
                {
                    if (*p != nId)
                        *pTo++ = *p;
                }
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
        const uint8_t nFlag = pRecord->nFlag13A;
        Entry_1402D73A0* const pEnd = pLists->aEntries + pLists->nEntryCount;
        --pLists->nEntryCount;
        Entry_1402D73A0* p = pLists->aEntries;
        for (; p != pEnd; ++p)
        {
            if (p->nValue == nValue && p->nFlag == nFlag)
                break;
        }
        Entry_1402D73A0* pTo = p;
        for (; p != pEnd; ++p)
        {
            if (!(p->nValue == nValue && p->nFlag == nFlag))
            {
                Entry_1402D73A0* const pSlot = pTo++;
                pSlot->nValue = p->nValue;
                pSlot->nFlag = p->nFlag;
            }
        }
    }
}
