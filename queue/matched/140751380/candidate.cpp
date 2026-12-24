// Unlinks every node of an intrusive circular list, clearing each node's links, and leaves the head empty.

struct Link
{
    Link* pNext;
    Link* pPrev;
};

// 0x0000000140751380
void sub_0000000140751380(Link* pHead)
{
    Link* pNode = pHead->pNext;
    while (pNode != pHead)
    {
        Link* pNext = pNode->pNext;
        pNode->pPrev = nullptr;
        pNode->pNext = nullptr;
        pNode = pNext;
    }
    pHead->pPrev = nullptr;
    pHead->pNext = nullptr;
}
