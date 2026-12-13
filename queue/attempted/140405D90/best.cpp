#include "D2Assert.h"

struct Node_140405D90
{
    char unk0x00[8];
    int nId;                                // 0x08
    char unk0x0C[0x158 - 0xC];
    Node_140405D90* pNext;                  // 0x158
};

struct Owner_140405D90
{
    char unk0x00[8];
    void* pContext;                         // 0x08
};

Node_140405D90** sub_0000000140377260(int nKind, void* pContext, int nId);   // 0x0000000140377260

// Finds the node with the given id in the list of kind 3 for the owner's context.
// 0x0000000140405D90
Node_140405D90* sub_0000000140405D90(Owner_140405D90* pThis, int* pId)
{
    int nId = *pId;
    D2_ASSERT(pThis->pContext);
    Node_140405D90** ppHead = sub_0000000140377260(3, pThis->pContext, nId);
    if (!ppHead)
        return nullptr;
    for (Node_140405D90* pNode = *ppHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return pNode;
    }
    return nullptr;
}
