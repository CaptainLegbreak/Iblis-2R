// Empties a circular list: resets the head to point at itself with no entries, then releases each node's handle
// (when it has one) and frees the node.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

struct Node_14081A100
{
    Node_14081A100* pPrev;                  // 0x00
    Node_14081A100* pNext;                  // 0x08
    void* pUnk0x10;                         // 0x10
    void* pHandle;                          // 0x18
};

struct List_14081A100
{
    Node_14081A100* pPrev;                  // 0x00
    Node_14081A100* pNext;                  // 0x08
    unsigned long long nCount;              // 0x10
};

// 0x000000014081A100
void sub_000000014081A100(List_14081A100* pList)
{
    Node_14081A100* pNode = pList->pNext;
    Node_14081A100* pHead = (Node_14081A100*)pList;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nCount = 0;

    while (pNode != pHead)
    {
        Node_14081A100* pNext = pNode->pNext;
        if (pNode->pHandle)
            sub_00000001409198E0((sub_00000001409198E0Strc*)pNode->pHandle);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
