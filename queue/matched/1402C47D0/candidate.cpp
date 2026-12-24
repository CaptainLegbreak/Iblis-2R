#include "D2Assert.h"

struct Entry_1402C47D0
{
    int nId;                        // 0x00
    char pad04[0x0C];
};

struct Slot_1402C47D0
{
    char pad000[0x2E8];
    bool bEnabled;                  // 0x2F0
};

struct Data_1402C47D0
{
    char pad0000[0x1D0];
    Slot_1402C47D0* aSlots[1];      // 0x1D0
    char pad01D8[0x5820 - 0x1D8];
    Entry_1402C47D0* pEntries;      // 0x5820
    unsigned long long nEntries;    // 0x5828
};

inline bool Contains_1402C47D0(const Data_1402C47D0* pData, int nId)
{
    for (Entry_1402C47D0* pEntry = pData->pEntries; pEntry != pData->pEntries + pData->nEntries; ++pEntry)
    {
        if (pEntry->nId == nId)
            return true;
    }
    return false;
}

struct Unit_1402C47D0
{
    char pad00[0xD8];
    Data_1402C47D0* pData;          // 0xD8
};

// Whether slot nIndex exists and its enabled flag agrees with nIndex being in the entry list (true only when both).
// 0x00000001402C47D0
bool sub_00000001402C47D0(void* pGame, Unit_1402C47D0* pUnit, int nIndex)
{
    D2_ASSERT(pUnit);
    Data_1402C47D0* pData = pUnit->pData;
    Slot_1402C47D0* pSlot = pData->aSlots[nIndex];
    if (!pSlot)
        return false;
    bool bFound = Contains_1402C47D0(pData, nIndex);
    return bFound != pSlot->bEnabled ? false : bFound;
}
