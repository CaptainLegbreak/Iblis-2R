struct IAllocator_1409A20E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Device_1409A20E0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void ReleaseResource(void* pResource);     // slot 6
    char aUnknown08[8];
    IAllocator_1409A20E0* pAllocator;                  // 0x10
};

// A node of a circular doubly linked list whose head is a node too.
struct Node_1409A20E0
{
    Node_1409A20E0* pNext;              // 0x00
    Node_1409A20E0* pPrev;              // 0x08
    void* pResource;                    // 0x10

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct List_1409A20E0
{
    Node_1409A20E0* pNext;
    Node_1409A20E0* pPrev;
};

struct Pool_1409A20E0
{
    char aUnknown00[8];
    Device_1409A20E0* pDevice;          // 0x08
    List_1409A20E0 tPending;            // 0x10
    int nPending;                       // 0x20
    char aUnknown24[4];
    List_1409A20E0 aFree[3];            // 0x28
    char aUnknown58[0x0C];
    int nNodes;                         // 0x64

    void ReleaseList(List_1409A20E0* pList)
    {
        Node_1409A20E0* pHead = reinterpret_cast<Node_1409A20E0*>(pList);
        Node_1409A20E0* pNode = pList->pNext;
        Node_1409A20E0* pNext = pNode->pNext;
        while (pNode != pHead)
        {
            Device_1409A20E0* pOwner = pDevice;
            IAllocator_1409A20E0* pAllocator = pOwner->pAllocator;
            pOwner->ReleaseResource(pNode->pResource);
            pNode->Unlink();
            pAllocator->Free(pNode);
            --nNodes;
            pNode = pNext;
            pNext = pNext->pNext;
        }
    }

    void ReleaseAll();
};

// Releases the resources of every node in the three free lists and the pending list and frees the nodes.
// 0x00000001409A20E0
void Pool_1409A20E0::ReleaseAll()
{
    for (int i = 0; i < 3; ++i)
        ReleaseList(&aFree[i]);
    ReleaseList(&tPending);
    nPending = 0;
}
