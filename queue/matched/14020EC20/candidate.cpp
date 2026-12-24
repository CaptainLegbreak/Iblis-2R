#include "D2Assert.h"

struct Entry_14020EC20
{
    char unk0x00[0x20];
    int nId;                        // 0x20
    char unk0x24[0x68 - 0x24];
    Entry_14020EC20* pNext;         // 0x68
};

struct Data_14020EC20
{
    char unk0x00[0x1C];
    int nState;                     // 0x1C
    char unk0x20[0x90 - 0x20];
    Entry_14020EC20* pFirstList;    // 0xD0
    Entry_14020EC20* pSecondList;   // 0xD8
};

struct Unit_14020EC20
{
    char unk0x00[0x88];
    Data_14020EC20* pData;          // 0x88
};

// Finds the entry with the given id in the unit's two lists, while its state is negative.
// 0x000000014020EC20
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nId)
{
    D2_ASSERT(pUnit);
    Data_14020EC20* pData = pUnit->pData;
    if (pData && pData->nState < 0 && nId)
    {
        for (Entry_14020EC20* pEntry = pData->pFirstList; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nId == nId)
                return pEntry;
        }
        for (Entry_14020EC20* pEntry = pData->pSecondList; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nId == nId)
                return pEntry;
        }
    }
    return nullptr;
}
