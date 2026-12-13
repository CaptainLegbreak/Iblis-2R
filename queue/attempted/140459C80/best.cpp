#include "D2Assert.h"

struct Node_140459C80
{
    char unk0x00[8];
    int nId;                                // 0x08
    char unk0x0C[0x158 - 0xC];
    Node_140459C80* pNext;                  // 0x158
};

struct Holder_140459C80
{
    void* pContext;                         // 0x00
};

struct Owner_140459C80
{
    char unk0x00[8];
    Holder_140459C80* pHolder;              // 0x08
};

Node_140459C80** sub_0000000140377260(int nKind, void* pContext, int nId);   // 0x0000000140377260

// Finds the node with the given id in the list of kind 3 for the owner's context.
// 0x0000000140459C80
Node_140459C80* sub_0000000140459C80(Owner_140459C80* pThis, int* pId)
{
    Holder_140459C80* pHolder = pThis->pHolder;
    int nId = *pId;
    D2_ASSERT(pHolder->pContext);
    Node_140459C80** ppHead = sub_0000000140377260(3, pHolder->pContext, nId);
    if (!ppHead)
        return nullptr;
    for (Node_140459C80* pNode = *ppHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return pNode;
    }
    return nullptr;
}
