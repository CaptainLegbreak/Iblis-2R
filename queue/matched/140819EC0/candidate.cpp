struct Unk140819EC0Node
{
    Unk140819EC0Node* pNext;                // 0x00
    Unk140819EC0Node* pPrev;                // 0x08
};

// 0x0000000140819EC0
void sub_0000000140819EC0(Unk140819EC0Node* pHead)
{
    Unk140819EC0Node* pNode = pHead->pNext;
    while (pNode != pHead)
    {
        Unk140819EC0Node* pNext = pNode->pNext;
        pNode->pNext = pNode;
        pNode->pPrev = pNode;
        pNode = pNext;
    }
    pHead->pPrev = pHead;
    pHead->pNext = pHead;
}
