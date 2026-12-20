struct Offset_1401D9350
{
    int nX;
    int nY;
    int nUnused[2];
};

struct Source_1401D9350
{
    char pad0[8];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct Origin_1401D9350
{
    char pad0[0x80];
    Offset_1401D9350 tOffset;               // 0x80
};

struct Node_1401D9350
{
    int nType;                              // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int pad0C;
    Source_1401D9350* pSource;              // 0x10
    Node_1401D9350* pNext;                  // 0x18
};

struct Pool_1401D9350
{
    unsigned int nFlags;                    // 0x00
    char pad4[4];
    Node_1401D9350 aNodes[3000];            // 0x08
    unsigned int nUsed;                     // 0x17708
};

struct List_1401D9350
{
    char pad0[0x10];
    Node_1401D9350* pHead;                  // 0x10
};

// Takes the next node from the pool (3000 at most), points it at the source with its position scaled by 5 plus the
// origin's offset (in 1/8 units), marks the pool dirty and appends the node to the list.
// 0x00000001401D9350
void sub_00000001401D9350(Pool_1401D9350* pPool, List_1401D9350* pList, Source_1401D9350* pSource, Origin_1401D9350* pOrigin)
{
    unsigned int nIndex = pPool->nUsed++;
    if (nIndex >= 3000)
        return;
    Node_1401D9350* pNode = &pPool->aNodes[nIndex];
    pNode->nType = 1;
    pNode->pSource = pSource;
    pNode->pNext = nullptr;
    Offset_1401D9350 tOffset;
    if (!pOrigin)
        tOffset = Offset_1401D9350();
    else
        tOffset = pOrigin->tOffset;
    pNode->nX = (pSource->nX * 5 + tOffset.nX) * 8;
    pNode->nY = (pSource->nY * 5 + tOffset.nY) * 8;
    pPool->nFlags |= 8;
    if (!pList->pHead)
    {
        pList->pHead = pNode;
        return;
    }
    Node_1401D9350* pLast = pList->pHead;
    while (pLast->pNext)
        pLast = pLast->pNext;
    pLast->pNext = pNode;
}
