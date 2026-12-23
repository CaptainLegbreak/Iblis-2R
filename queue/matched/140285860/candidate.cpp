struct IAllocator_140285860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_140285860 {
    int nId;
    unsigned char reserved04[0xC];
    Node_140285860* pNext;
};

struct List_140285860 {
    unsigned char reserved[0x68];
    Node_140285860* pHead;
    Node_140285860* pTail;
    int nCount;
};

struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

// 0x0000000140285860
int sub_0000000140285860(List_140285860* pList, int nId)
{
    Node_140285860* pNode = pList->pHead;
    Node_140285860* pPrev = pList->pHead;
    while (pNode) {
        if (pNode->nId == nId) {
            if (pNode == pList->pHead)
                pList->pHead = pList->pHead->pNext;
            if (pNode == pList->pTail)
                pList->pTail = pPrev != pNode ? pPrev : 0;
            pPrev->pNext = pNode->pNext;
            --pList->nCount;
            sub_00000001407D0100();
            reinterpret_cast<IAllocator_140285860*>((char*)&allocator)->Free(pNode);
            return 1;
        }
        pPrev = pNode;
        pNode = pNode->pNext;
    }
    return 0;
}
