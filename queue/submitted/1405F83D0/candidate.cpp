struct Link_1405F83D0
{
    Link_1405F83D0* pNext;                  // 0x00
    Link_1405F83D0* pPrev;                  // 0x08
};

struct Target_1405F83D0
{
    int n00;                                // 0x00
    short n04;                              // 0x04
    char unk0x06[0x42 - 0x06];
    short n42;                              // 0x42
};

struct Node_1405F83D0
{
    char unk0x00[0x08];
    int nType;                              // 0x08
    char unk0x0C[0x1C - 0x0C];
    bool bActive;                           // 0x1C
    char unk0x1D[0x20 - 0x1D];
    void* p20;                              // 0x20
    Target_1405F83D0* pTarget;              // 0x28
    char unk0x30[0x38 - 0x30];
    void* p38;                              // 0x38
    char unk0x40[0x48 - 0x40];
    Link_1405F83D0 tLink;                   // 0x48
};

struct Owner_1405F83D0
{
    char unk0x00[0x48];
    Link_1405F83D0 tList;                   // 0x48
};

// 0x00000001405F83D0
void sub_00000001405F83D0(Owner_1405F83D0* pOwner, Node_1405F83D0* pNode, bool bKeep)
{
    if (!bKeep)
    {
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
    }

    pNode->p20 = nullptr;
    pNode->bActive = false;
    pNode->p38 = nullptr;

    Link_1405F83D0* pLink = &pNode->tLink;
    if (pLink->pNext)
    {
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
    }
    pLink->pPrev = nullptr;
    pLink->pNext = nullptr;

    Link_1405F83D0* pHead = &pOwner->tList;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}
