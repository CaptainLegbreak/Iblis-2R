#include "D2Assert.h"

struct Data_14029E430
{
    int n0;
};

struct Node_14029E430
{
    int nId;                         // 0x00
    char pad4[0x24 - 4];
    Data_14029E430 tData;                  // 0x24
    char padData[0x48 - 0x24 - 4];
    Node_14029E430* pNext;                 // 0x48
};

struct Record_14029E430
{
    char pad0[0x68];
    Data_14029E430 tData;                  // 0x68
};

struct Owner_14029E430
{
    char pad0[0x118];
    Node_14029E430* pFirst;                // 0x118
};

Record_14029E430* sub_0000000140258950(void* pContext, int nId);   // 0x0000000140258950

// Finds the data for nId in the owner's list, or falls back to the shared record for that id.
// 0x000000014029E430
Data_14029E430* sub_000000014029E430(void* pContext, Owner_14029E430* pOwner, int nId)
{
    for (Node_14029E430* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
    {
        D2_ASSERT(pNode->nId);
        if (nId == pNode->nId)
            return &pNode->tData;
    }
    return &sub_0000000140258950(pContext, nId)->tData;
}
