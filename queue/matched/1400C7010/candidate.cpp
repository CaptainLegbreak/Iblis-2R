// Returns whether the owner's list (reached through its data at +0x78) holds an entry with the given id; asserts on a missing owner or data.
#include "D2Assert.h"

struct Entry_1400C7010
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0xB0 - 0x08];
    Entry_1400C7010* pNext;                     // 0xB0
};

struct Data_1400C7010
{
    char aUnk000[0x440];
    Entry_1400C7010* pFirst;                    // 0x440
};

struct Owner_1400C7010
{
    char aUnk00[0x78];
    Data_1400C7010* pData;                      // 0x78
};

// 0x00000001400C7010
int sub_00000001400C7010(Owner_1400C7010* pOwner, int nId)
{
    D2_ASSERT(pOwner && pOwner->pData);
    for (Entry_1400C7010* pEntry = pOwner->pData->pFirst; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == nId)
            return 1;
    }
    return 0;
}
