struct Offset_140196B30
{
    int nX;
    int nY;
    int nUnused[2];
};

struct Source_140196B30
{
    char pad0[8];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct Origin_140196B30
{
    char pad0[0x80];
    Offset_140196B30 tOffset;               // 0x80
};

struct Node_140196B30
{
    int nType;                              // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int pad0C;
    Source_140196B30* pSource;              // 0x10
    Node_140196B30* pNext;                  // 0x18
};

struct Pool_140196B30
{
    unsigned int nFlags;                    // 0x00
    char pad4[4];
    Node_140196B30 aNodes[3000];            // 0x08
    unsigned int nUsed;                     // 0x17708
};

struct List_140196B30
{
    char pad0[0x10];
    Node_140196B30* pHead;                  // 0x10
};

// Takes the next node from the pool (3000 at most), points it at the source with its position scaled by 5 plus the
// origin's offset (in 1/8 units), marks the pool dirty and appends the node to the list.
// 0x0000000140196B30
void sub_0000000140196B30(Pool_140196B30* pPool, List_140196B30* pList, Source_140196B30* pSource, Origin_140196B30* pOrigin)
{
    unsigned int nIndex = pPool->nUsed++;
    if (nIndex >= 3000)
        return;
    Node_140196B30* pNode = &pPool->aNodes[nIndex];
    pNode->nType = 1;
    pNode->pSource = pSource;
    pNode->pNext = nullptr;
    Offset_140196B30 tOffset;
    if (!pOrigin)
        tOffset = Offset_140196B30();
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
    Node_140196B30* pLast = pList->pHead;
    while (pLast->pNext)
        pLast = pLast->pNext;
    pLast->pNext = pNode;
}
