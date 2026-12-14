#include "D2Assert.h"

struct Entry_140254A60
{
    char unk0x00[0x20];
    int nId;                        // 0x20
    char unk0x24[0x68 - 0x24];
    Entry_140254A60* pNext;         // 0x68
};

struct Data_140254A60
{
    char unk0x00[0x1C];
    int nState;                     // 0x1C
    char unk0x20[0xD0 - 0x20];
    Entry_140254A60* pFirstList;    // 0xD0
    Entry_140254A60* pSecondList;   // 0xD8
};

struct Unit_140254A60
{
    char unk0x00[0x88];
    Data_140254A60* pData;          // 0x88
};

// Finds the entry with the given id in the unit's two lists, while its state is negative.
// 0x0000000140254A60
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nId)
{
    D2_ASSERT(pUnit);
    Data_140254A60* pData = pUnit->pData;
    if (pData && pData->nState < 0 && nId)
    {
        for (Entry_140254A60* pEntry = pData->pFirstList; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nId == nId)
                return pEntry;
        }
        for (Entry_140254A60* pEntry = pData->pSecondList; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nId == nId)
                return pEntry;
        }
    }
    return nullptr;
}
