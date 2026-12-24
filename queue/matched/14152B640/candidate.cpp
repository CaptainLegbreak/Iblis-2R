struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_14152B640
{
    Node_14152B640* pPrev;                  // 0x00
    Node_14152B640* pNext;                  // 0x08
    void* pData;                            // 0x10
    unsigned long long nCount;              // 0x18
    long long nCapacity;                    // 0x20
};

struct List_14152B640
{
    Node_14152B640* pPrev;                  // 0x00
    Node_14152B640* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

extern List_14152B640 g_0000000141AD0BF8;   // 0x0000000141AD0BF8

// Static destructor: empties the list (sentinel points at itself, size 0), then frees each node's buffer (unless
// borrowed) and the node itself.
// 0x000000014152B640
void sub_000000014152B640()
{
    Node_14152B640* pNode = g_0000000141AD0BF8.pNext;
    Node_14152B640* pHead = (Node_14152B640*)&g_0000000141AD0BF8;
    g_0000000141AD0BF8.pNext = pHead;
    g_0000000141AD0BF8.pPrev = pHead;
    g_0000000141AD0BF8.nSize = 0;
    while (pNode != pHead)
    {
        Node_14152B640* pNext = pNode->pNext;
        if (pNode->nCapacity >= 0)
        {
            void* pData = pNode->pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pData);
        }
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        pAllocator->pVtbl->Free(pAllocator, pNode);
        pNode = pNext;
    }
}
