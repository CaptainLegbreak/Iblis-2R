#include "D2Assert.h"

struct Data_1402E6240
{
    int n0;
};

struct Node_1402E6240
{
    int nId;                         // 0x00
    char pad4[0x24 - 4];
    Data_1402E6240 tData;                  // 0x24
    char padData[0x48 - 0x24 - 4];
    Node_1402E6240* pNext;                 // 0x48
};

struct Record_1402E6240
{
    char pad0[0x68];
    Data_1402E6240 tData;                  // 0x68
};

struct Owner_1402E6240
{
    char pad0[0x118];
    Node_1402E6240* pFirst;                // 0x118
};

Record_1402E6240* sub_00000001402A06A0(void* pContext, int nId);   // 0x00000001402A06A0

// Finds the data for nId in the owner's list, or falls back to the shared record for that id.
// 0x00000001402E6240
Data_1402E6240* sub_00000001402E6240(void* pContext, Owner_1402E6240* pOwner, int nId)
{
    for (Node_1402E6240* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
    {
        D2_ASSERT(pNode->nId);
        if (nId == pNode->nId)
            return &pNode->tData;
    }
    return &sub_00000001402A06A0(pContext, nId)->tData;
}
