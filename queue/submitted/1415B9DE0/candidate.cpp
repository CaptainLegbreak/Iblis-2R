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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_1415B9DE0
{
    Node_1415B9DE0* pPrev;                  // 0x00
    Node_1415B9DE0* pNext;                  // 0x08
    void* pData;                            // 0x10
    unsigned long long nCount;              // 0x18
    long long nCapacity;                    // 0x20
};

struct List_1415B9DE0
{
    Node_1415B9DE0* pPrev;                  // 0x00
    Node_1415B9DE0* pNext;                  // 0x08
    unsigned long long nSize;               // 0x10
};

extern List_1415B9DE0 g_0000000141BBC168;   // 0x0000000141BBC168

// Static destructor: empties the list (sentinel points at itself, size 0), then frees each node's buffer (unless
// borrowed) and the node itself.
// 0x00000001415B9DE0
void sub_00000001415B9DE0()
{
    Node_1415B9DE0* pNode = g_0000000141BBC168.pNext;
    Node_1415B9DE0* pHead = (Node_1415B9DE0*)&g_0000000141BBC168;
    g_0000000141BBC168.pNext = pHead;
    g_0000000141BBC168.pPrev = pHead;
    g_0000000141BBC168.nSize = 0;
    while (pNode != pHead)
    {
        Node_1415B9DE0* pNext = pNode->pNext;
        if (pNode->nCapacity >= 0)
        {
            void* pData = pNode->pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pData);
        }
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pVtbl->Free(pAllocator, pNode);
        pNode = pNext;
    }
}
