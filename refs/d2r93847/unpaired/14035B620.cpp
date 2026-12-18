// 0x000000014035B620  terror zone level lookup
// D2R-only (Terror Zones): the terror zone level entry for a level id in the zone set active now (0x14035DB10 for
// the current time): searched through the set's zone groups (+0x268, 0x20 bytes each, holding 0x3E8-byte zones)
// and then its own zones (+0x250); each zone lists 0x38-byte level entries (+0x88). Null for an id outside Levels.txt
// (its record count narrowed to int) or no match.
#include "D2Assert.h"

template <typename TimeType>
TimeType __cdecl common_time(TimeType* const pResult);

struct D2TerrorZoneLevel
{
    int nLevelId;                                    // +0x00
    char _unk0x04[0x34];
};

struct D2TerrorZone
{
    char _unk0x000[0x88];
    D2TerrorZoneLevel* pLevels;                      // +0x088
    unsigned long long nLevels;                      // +0x090
    char _unk0x098[0x3E8 - 0x98];
};

struct D2TerrorZoneGroup
{
    char _unk0x00[0x8];
    D2TerrorZone* pZones;                            // +0x08
    unsigned long long nZones;                       // +0x10
    char _unk0x18[0x8];
};

struct D2TerrorZoneSet
{
    char _unk0x000[0x250];
    D2TerrorZone* pZones;                            // +0x250
    unsigned long long nZones;                       // +0x258
    char _unk0x260[0x8];
    D2TerrorZoneGroup* pGroups;                      // +0x268
    unsigned long long nGroups;                      // +0x270
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x1468];
    unsigned long long nLevelsTxtRecordCount;        // +0x1468
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
D2TerrorZoneSet* sub_000000014035DB10(long long nTime, int nArg);   // 0x000000014035DB10

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline D2TerrorZoneLevel* TERRORZONE_FindLevel(D2TerrorZone* pZone, int nLevelId)
{
    for (D2TerrorZoneLevel* pLevel = pZone->pLevels; pLevel != pZone->pLevels + pZone->nLevels; ++pLevel)
    {
        if (pLevel->nLevelId == nLevelId)
        {
            return pLevel;
        }
    }

    return nullptr;
}

// 0x000000014035B620
D2TerrorZoneLevel* sub_000000014035B620(unsigned char nDataSet, int nLevelId)
{
    if (nLevelId <= 0 && nLevelId >= NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nLevelsTxtRecordCount))
    {
        return nullptr;
    }

    const long long nTime = common_time<long long>(nullptr);
    D2TerrorZoneSet* pSet = sub_000000014035DB10(nTime, 0);
    if (!pSet)
    {
        return nullptr;
    }

    for (D2TerrorZoneGroup* pGroup = pSet->pGroups; pGroup != pSet->pGroups + pSet->nGroups; ++pGroup)
    {
        for (D2TerrorZone* pZone = pGroup->pZones; pZone != pGroup->pZones + pGroup->nZones; ++pZone)
        {
            if (D2TerrorZoneLevel* pLevel = TERRORZONE_FindLevel(pZone, nLevelId))
            {
                return pLevel;
            }
        }
    }

    for (D2TerrorZone* pZone = pSet->pZones; pZone != pSet->pZones + pSet->nZones; ++pZone)
    {
        if (D2TerrorZoneLevel* pLevel = TERRORZONE_FindLevel(pZone, nLevelId))
        {
            return pLevel;
        }
    }

    return nullptr;
}
