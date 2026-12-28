// 0x0000000141322630

struct Item_1413227B0
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
    void* pTag;                             // 0x10
    void* pData;                            // 0x18
    char aBuffer[1];                        // 0x20
};

struct Node_141321B40
{
    Node_141321B40* pNext;                  // 0x00
};

struct FreeList_141321B40
{
    Node_141321B40* pHead;                  // 0x00
    volatile long nLock;                    // 0x08

    Node_141321B40* Pop();
};

struct Source_141321F90
{
    virtual void Slot0();
    virtual Item_1413227B0* Acquire(unsigned long long nSize);
    virtual void Release(void* pItem);
};

extern FreeList_141321B40 g_0000000141DCE2B0;   // 0x0000000141DCE2B0
extern Source_141321F90* g_0000000141D21388;    // 0x0000000141D21388

bool sub_0000000141322680(void* pData, int nSize);   // 0x0000000141322680

// 0x0000000141322630
Item_1413227B0* sub_0000000141322630()
{
    Item_1413227B0* pItem = reinterpret_cast<Item_1413227B0*>(g_0000000141DCE2B0.Pop());
    if (!pItem)
        return nullptr;
    if (sub_0000000141322680(pItem->pData, (int)pItem->nSize))
    {
        g_0000000141D21388->Release(pItem);
        return nullptr;
    }
    return pItem;
}
