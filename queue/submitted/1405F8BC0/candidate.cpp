struct Link_1405F8BC0
{
    Link_1405F8BC0* pNext;                  // 0x00
    Link_1405F8BC0* pPrev;                  // 0x08
};

struct Target_1405F8BC0
{
    int n00;                                // 0x00
    short n04;                              // 0x04
    char unk0x06[0x42 - 0x06];
    short n42;                              // 0x42
};

struct Node_1405F8BC0
{
    char unk0x00[0x08];
    int nType;                              // 0x08
    char unk0x0C[0x1C - 0x0C];
    bool bActive;                           // 0x1C
    char unk0x1D[0x20 - 0x1D];
    void* p20;                              // 0x20
    Target_1405F8BC0* pTarget;              // 0x28
    char unk0x30[0x38 - 0x30];
    void* p38;                              // 0x38
    char unk0x40[0x48 - 0x40];
    Link_1405F8BC0 tLink;                   // 0x48
};

struct Owner_1405F8BC0
{
    char unk0x00[0x08];
    Node_1405F8BC0* pNodes;                 // 0x08
    char unk0x10[0x48 - 0x10];
    Link_1405F8BC0 tList;                   // 0x48
};

// Frees the node behind a handle: clears its target's field, then moves it to the end of the owner's list.
// 0x00000001405F8BC0
void sub_00000001405F8BC0(Owner_1405F8BC0* pOwner, short nHandle)
{
    if (nHandle == 0)
        return;
    Node_1405F8BC0* pNode = &pOwner->pNodes[nHandle - 1];
    if (!pNode->bActive)
        return;
    switch (pNode->nType)
    {
    case 1:
    case 4:
        pNode->pTarget->n00 = 0;
        break;
    case 2:
        pNode->pTarget->n42 = 0;
        break;
    case 3:
        pNode->pTarget->n04 = 0;
        break;
    }
    pNode->p20 = nullptr;
    pNode->bActive = false;
    pNode->p38 = nullptr;
    Link_1405F8BC0* pLink = &pNode->tLink;
    if (pLink->pNext)
    {
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
    }
    pLink->pPrev = nullptr;
    pLink->pNext = nullptr;
    Link_1405F8BC0* pHead = &pOwner->tList;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}
