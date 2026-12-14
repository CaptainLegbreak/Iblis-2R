struct Node_0000000140CA3D00
{
    char unk0x00[0x18];
    Node_0000000140CA3D00* pNext;     // 0x18
    Node_0000000140CA3D00* pPrev;     // 0x20
};

struct List_0000000140CA3D00
{
    char unk0x00[0x20];
    Node_0000000140CA3D00* pHead;     // 0x20
    Node_0000000140CA3D00* pTail;     // 0x28
};

// Unlinks a node from the intrusive list and clears its links.
// 0x0000000140CA3D00
void sub_0000000140CA3D00(List_0000000140CA3D00* pList, Node_0000000140CA3D00* pNode)
{
    Node_0000000140CA3D00* pHead = pList->pHead;
    if (!pHead)
        return;
    if (pNode == pHead)
    {
        Node_0000000140CA3D00* pNext = pHead->pNext;
        pList->pHead = pNext;
        if (pNext)
            pNext->pPrev = nullptr;
        else
            pList->pTail = nullptr;
        pHead->pNext = nullptr;
        pHead->pPrev = nullptr;
        return;
    }
    Node_0000000140CA3D00* pTail = pList->pTail;
    if (pNode == pTail)
    {
        Node_0000000140CA3D00* pPrev = pTail->pPrev;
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
