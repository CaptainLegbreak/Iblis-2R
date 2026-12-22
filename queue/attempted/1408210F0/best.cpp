struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use (as in the verified 0x14005F330 unit).
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// From the verified 0x140823CB0 unit.
struct Node_140823CB0
{
    Node_140823CB0* pParent;
    Node_140823CB0* pLeft;                  // 0x08
    Node_140823CB0* pRight;                 // 0x10
    bool bFree;                             // 0x18
};
void sub_0000000140823CB0(void* pTree, Node_140823CB0* pNode);   // 0x0000000140823CB0

// An item kept in the tree; its tree hook sits at +0x18 and it is chained through +0x40 while in the pool.
struct Item_1408210F0
{
    char unk0x00[0x08];
    char tValue[0x10];                      // 0x08
    Node_140823CB0 tHook;                   // 0x18
    char unk0x38[0x08];
    Item_1408210F0* pNextFree;              // 0x40
};

struct Pool_1408210F0
{
    Item_1408210F0* pFree;                  // 0x00
    char unk0x08[0x08];
    unsigned int nLive;                     // 0x10
    unsigned int nFree;                     // 0x14
    char unk0x18[0x10];
    unsigned short nMaxFree;                // 0x28
};

struct Tree_1408210F0
{
    Node_140823CB0 tHeader;                 // root, leftmost, rightmost

    bool Empty() const
    {
        return tHeader.pLeft == &tHeader && tHeader.pRight == &tHeader;
    }
    void UnlinkAll()
    {
        Node_140823CB0* pNode = tHeader.pParent;
        while (pNode)
        {
            sub_0000000140823CB0(this, pNode->pLeft);
            Node_140823CB0* pNext = pNode->pRight;
            pNode->pRight = nullptr;
            pNode->pLeft = nullptr;
            pNode->pParent = nullptr;
            pNode->bFree = true;
            pNode = pNext;
        }
        tHeader.pParent = nullptr;
        tHeader.pLeft = &tHeader;
        tHeader.pRight = &tHeader;
    }
};

void sub_0000000140820670(Tree_1408210F0* pTree, void* pValue);   // 0x0000000140820670
void sub_0000000140823C20(Item_1408210F0* pItem);   // 0x0000000140823C20

struct Set_1408210F0
{
    Pool_1408210F0* pPool;                  // 0x00
    char unk0x08[0x08];
    Tree_1408210F0 tTree;                   // 0x10

    void Release(Item_1408210F0* pItem)
    {
        Pool_1408210F0* p = pPool;
        --p->nLive;
        if (p->nFree < p->nMaxFree)
        {
            pItem->pNextFree = p->pFree;
            ++p->nFree;
            p->pFree = pItem;
        }
        else if (pItem)
            sub_0000000140823C20(pItem);
    }
};

// Empties the set back into its pool, then frees the set itself.
// 0x00000001408210F0
Set_1408210F0* sub_00000001408210F0(Set_1408210F0* pThis)
{
    while (!pThis->tTree.Empty())
    {
        Item_1408210F0* pItem = reinterpret_cast<Item_1408210F0*>(reinterpret_cast<char*>(pThis->tTree.tHeader.pLeft) - 0x18);
        sub_0000000140820670(&pThis->tTree, pItem->tValue);
        pThis->Release(pItem);
    }
    pThis->tTree.UnlinkAll();
    IAllocator* pAllocator = GetAllocator();
    if (pThis)
        pAllocator->Free(pThis);
    return pThis;
}
