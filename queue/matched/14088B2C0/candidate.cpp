struct Unk14088B2C0Node
{
    Unk14088B2C0Node* pNext;                // 0x00
    Unk14088B2C0Node* pPrev;                // 0x08
};

// 0x000000014088B2C0
void sub_000000014088B2C0(Unk14088B2C0Node* pHead)
{
    Unk14088B2C0Node* pNode = pHead->pNext;
    while (pNode != pHead)
    {
        Unk14088B2C0Node* pNext = pNode->pNext;
        pNode->pNext = pNode;
        pNode->pPrev = pNode;
        pNode = pNext;
    }
    pHead->pPrev = pHead;
    pHead->pNext = pHead;
}
