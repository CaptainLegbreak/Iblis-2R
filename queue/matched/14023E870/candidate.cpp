struct IAllocator_14023E870
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_14023E870 {
    int nId;
    unsigned char reserved04[0xC];
    Node_14023E870* pNext;
};

struct List_14023E870 {
    unsigned char reserved[0x68];
    Node_14023E870* pHead;
    Node_14023E870* pTail;
    int nCount;
};

struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

// 0x000000014023E870
int sub_000000014023E870(List_14023E870* pList, int nId)
{
    Node_14023E870* pNode = pList->pHead;
    Node_14023E870* pPrev = pList->pHead;
    while (pNode) {
        if (pNode->nId == nId) {
            if (pNode == pList->pHead)
                pList->pHead = pList->pHead->pNext;
            if (pNode == pList->pTail)
                pList->pTail = pPrev != pNode ? pPrev : 0;
            pPrev->pNext = pNode->pNext;
            --pList->nCount;
            sub_000000014075F1C0();
            reinterpret_cast<IAllocator_14023E870*>((char*)&allocator)->Free(pNode);
            return 1;
        }
        pPrev = pNode;
        pNode = pNode->pNext;
    }
    return 0;
}
