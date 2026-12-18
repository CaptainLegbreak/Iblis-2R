// 0x0000000140090C70  Source/D2Client/Game/Game.cpp
// D2R-only (Terror Zones, automap): looks a level up in the client's terror-zone table (a blz::unique_ptr global,
// asserted non-null by its operator->). Found: the entry's value and its zone id. Not found: no value, and the
// first nonzero zone id of the table as the fallback. Written with an explicit result pointer: returned by value the
// hidden pointer's home slot takes the assert closure, and rbx/rsi save one slot higher than the original.
#include "D2Assert.h"

struct D2TerrorZoneLevelStrc
{
    int nLevelId;                                      // +0x00
    int nUnk04;                                        // +0x04
    int nValue;                                        // +0x08
    int nZoneId;                                       // +0x0C
    int nUnk10;                                        // +0x10
};

struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x80];
    D2TerrorZoneLevelStrc* pLevels;                    // +0x80
    unsigned long long nLevels;                        // +0x88
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* pObject;

    T* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

struct D2TerrorZoneOptionalStrc
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04
};

struct D2TerrorZoneLookupStrc
{
    D2TerrorZoneOptionalStrc tValue;                   // +0x00
    int nZoneId;                                       // +0x08
};

extern TerrorZoneUniquePtr<D2TerrorZoneTableStrc> g_0000000142A236E0;   // 0x0000000142A236E0

// 0x0000000140090C70
D2TerrorZoneLookupStrc* sub_0000000140090C70(D2TerrorZoneLookupStrc* pResult, int nLevelId)
{
    int nZoneId = 0;
    D2TerrorZoneTableStrc* pTable = g_0000000142A236E0.operator->();
    for (D2TerrorZoneLevelStrc* pLevel = pTable->pLevels; pLevel != pTable->pLevels + pTable->nLevels; ++pLevel)
    {
        if (pLevel->nLevelId == nLevelId)
        {
            pResult->tValue.bHasValue = true;
            pResult->tValue.nValue = pLevel->nValue;
            pResult->nZoneId = pLevel->nZoneId;
            return pResult;
        }

        if (!nZoneId && pLevel->nZoneId)
        {
            nZoneId = pLevel->nZoneId;
        }
    }

    pResult->tValue.bHasValue = false;
    pResult->nZoneId = nZoneId;
    return pResult;
}
