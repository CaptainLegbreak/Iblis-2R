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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use (as in the verified 0x14005F330 unit).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// non-original: verified 0x140823CB0 kept in this unit (internal linkage, noinline) so the compiler knows which registers it leaves alone, as LTCG did.
namespace {
struct Node_140823CB0
{
    Node_140823CB0* pParent;
    Node_140823CB0* pLeft;                  // 0x08
    Node_140823CB0* pRight;                 // 0x10
    bool bFree;                             // 0x18
};

__declspec(noinline)
// 0x0000000140823CB0
void sub_0000000140823CB0(void* pTree, Node_140823CB0* pNode)
{
    while (pNode)
    {
        sub_0000000140823CB0(pTree, pNode->pLeft);
        Node_140823CB0* pNext = pNode->pRight;
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
        pNode->pParent = nullptr;
        pNode->bFree = true;
        pNode = pNext;
    }
}
}

// An item kept in the tree; its tree hook sits at +0x18 and it is chained through +0x40 while in the pool.
struct Object_140823C20
{
    char unk0x00[0x08];
    char tValue[0x10];                      // 0x08
    Node_140823CB0 tHook;                   // 0x18
    char unk0x38[0x08];
    Object_140823C20* pNextFree;              // 0x40
};

struct Pool_1408210F0
{
    Object_140823C20* pFree;                  // 0x00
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

struct RBNode_140820CD0;
struct Tree_140BC4C30
{
    RBNode_140820CD0* pRoot;        // 0x00
    RBNode_140820CD0* pLeftmost;    // 0x08
    RBNode_140820CD0* pRightmost;   // 0x10
};
struct Key_140820670;
struct Map_140820670 : Tree_140BC4C30
{
    unsigned long long Erase(const Key_140820670* pKey);   // 0x0000000140820670
};
Object_140823C20* sub_0000000140823C20(Object_140823C20* pObject);   // 0x0000000140823C20

struct Set_1408210F0
{
    Pool_1408210F0* pPool;                  // 0x00
    char unk0x08[0x08];
    Tree_1408210F0 tTree;                   // 0x10

    void Release(Object_140823C20* pItem)
    {
        Pool_1408210F0* p = pPool;
        --p->nLive;
        if (p->nFree >= p->nMaxFree)
        {
            if (pItem)
                sub_0000000140823C20(pItem);
        }
        else
        {
            pItem->pNextFree = p->pFree;
            ++p->nFree;
            p->pFree = pItem;
        }
    }
};

// Empties the set back into its pool, then frees the set itself.
// 0x00000001408210F0
Set_1408210F0* sub_00000001408210F0(Set_1408210F0* pThis)
{
    while (!pThis->tTree.Empty())
    {
        Object_140823C20* pItem = reinterpret_cast<Object_140823C20*>(reinterpret_cast<char*>(pThis->tTree.tHeader.pLeft) - 0x18);
        reinterpret_cast<Map_140820670*>(&pThis->tTree)->Erase(reinterpret_cast<const Key_140820670*>(pItem->tValue));
        pThis->Release(pItem);
    }
    Tree_1408210F0& tTree = pThis->tTree;
    Node_140823CB0* pNode = tTree.tHeader.pParent;
    while (pNode)
    {
        sub_0000000140823CB0(&tTree, pNode->pLeft);
        Node_140823CB0* pNext = pNode->pRight;
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
        pNode->pParent = nullptr;
        pNode->bFree = true;
        pNode = pNext;
    }
    IAllocator* pAllocator = g_pAllocator;
    tTree.tHeader.pParent = nullptr;
    tTree.tHeader.pLeft = &tTree.tHeader;
    tTree.tHeader.pRight = &tTree.tHeader;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    if (pThis)
        pAllocator->Free(pThis);
    return pThis;
}
