#include "D2Assert.h"

struct Entry_14030D690
{
    int nId;                        // 0x00
    char pad04[0x0C];
};

struct Slot_14030D690
{
    char pad000[0x2F0];
    bool bEnabled;                  // 0x2F0
};

struct Data_14030D690
{
    char pad0000[0x1D0];
    Slot_14030D690* aSlots[1];      // 0x1D0
    char pad01D8[0x5820 - 0x1D8];
    Entry_14030D690* pEntries;      // 0x5820
    unsigned long long nEntries;    // 0x5828
};

inline bool Contains_14030D690(const Data_14030D690* pData, int nId)
{
    for (Entry_14030D690* pEntry = pData->pEntries; pEntry != pData->pEntries + pData->nEntries; ++pEntry)
    {
        if (pEntry->nId == nId)
            return true;
    }
    return false;
}

struct Unit_14030D690
{
    char pad00[0xD8];
    Data_14030D690* pData;          // 0xD8
};

// Whether slot nIndex exists and its enabled flag agrees with nIndex being in the entry list (true only when both).
// 0x000000014030D690
bool sub_000000014030D690(void* pGame, Unit_14030D690* pUnit, int nIndex)
{
    D2_ASSERT(pUnit);
    Data_14030D690* pData = pUnit->pData;
    Slot_14030D690* pSlot = pData->aSlots[nIndex];
    if (!pSlot)
        return false;
    bool bFound = Contains_14030D690(pData, nIndex);
    return bFound != pSlot->bEnabled ? false : bFound;
}
