#include "D2Assert.h"

struct Data_1402CA680
{
    int n0;
};

struct Node_1402CA680
{
    int nId;                         // 0x00
    Data_1402CA680 tData;                  // 0x4
    char padData[0x48 - 0x4 - 4];
    Node_1402CA680* pNext;                 // 0x48
};

struct Record_1402CA680
{
    char pad0[0x48];
    Data_1402CA680 tData;                  // 0x48
};

struct Owner_1402CA680
{
    char pad0[0x118];
    Node_1402CA680* pFirst;                // 0x118
};

Record_1402CA680* sub_00000001402A06A0(void* pContext, int nId);   // 0x00000001402A06A0

// Finds the data for nId in the owner's list, or falls back to the shared record for that id.
// 0x00000001402CA680
Data_1402CA680* sub_00000001402CA680(void* pContext, Owner_1402CA680* pOwner, int nId)
{
    for (Node_1402CA680* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
    {
        D2_ASSERT(pNode->nId);
        if (nId == pNode->nId)
            return &pNode->tData;
    }
    return &sub_00000001402A06A0(pContext, nId)->tData;
}
