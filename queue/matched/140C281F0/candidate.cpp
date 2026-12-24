struct Node_0000000140C281F0
{
    char unk0x00[0x18];
    Node_0000000140C281F0* pNext;     // 0x18
    Node_0000000140C281F0* pPrev;     // 0x20
};

struct List_0000000140C281F0
{
    char unk0x00[0x20];
    Node_0000000140C281F0* pHead;     // 0x20
    Node_0000000140C281F0* pTail;     // 0x28
};

// Unlinks a node from the intrusive list and clears its links.
// 0x0000000140C281F0
void sub_0000000140C281F0(List_0000000140C281F0* pList, Node_0000000140C281F0* pNode)
{
    Node_0000000140C281F0* pHead = pList->pHead;
    if (!pHead)
        return;
    if (pNode == pHead)
    {
        Node_0000000140C281F0* pNext = pHead->pNext;
        pList->pHead = pNext;
        if (pNext)
            pNext->pPrev = nullptr;
        else
            pList->pTail = nullptr;
        pHead->pNext = nullptr;
        pHead->pPrev = nullptr;
        return;
    }
    Node_0000000140C281F0* pTail = pList->pTail;
    if (pNode == pTail)
    {
        Node_0000000140C281F0* pPrev = pTail->pPrev;
        pList->pTail = pPrev;
        pPrev->pNext = nullptr;
    }
    else
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
    }
    pNode->pNext = nullptr;
    pNode->pPrev = nullptr;
}
