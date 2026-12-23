// Empties a circular list: resets the head to point at itself with no entries, then releases each node's handle
// (when it has one) and frees the node.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

struct Node_14088B500
{
    Node_14088B500* pPrev;                  // 0x00
    Node_14088B500* pNext;                  // 0x08
    void* pUnk0x10;                         // 0x10
    void* pHandle;                          // 0x18
};

struct List_14088B500
{
    Node_14088B500* pPrev;                  // 0x00
    Node_14088B500* pNext;                  // 0x08
    unsigned long long nCount;              // 0x10
};

// 0x000000014088B500
void sub_000000014088B500(List_14088B500* pList)
{
    Node_14088B500* pNode = pList->pNext;
    Node_14088B500* pHead = (Node_14088B500*)pList;
    pList->pNext = pHead;
    pList->pPrev = pHead;
    pList->nCount = 0;

    while (pNode != pHead)
    {
        Node_14088B500* pNext = pNode->pNext;
        if (pNode->pHandle)
            sub_000000014098C480((sub_000000014098C480Strc*)pNode->pHandle);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
