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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use (as in the verified 0x14005F110 unit).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// non-original: verified 0x1407B2B90 kept in this unit (internal linkage, noinline) so the compiler knows which registers it leaves alone, as LTCG did.
namespace {
struct Node_1407B2B90
{
    Node_1407B2B90* pParent;
    Node_1407B2B90* pLeft;                  // 0x08
    Node_1407B2B90* pRight;                 // 0x10
    bool bFree;                             // 0x18
};

__declspec(noinline)
// 0x00000001407B2B90
void sub_00000001407B2B90(void* pTree, Node_1407B2B90* pNode)
{
    while (pNode)
    {
        sub_00000001407B2B90(pTree, pNode->pLeft);
        Node_1407B2B90* pNext = pNode->pRight;
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
        pNode->pParent = nullptr;
        pNode->bFree = true;
        pNode = pNext;
    }
}
}

// An item kept in the tree; its tree hook sits at +0x18 and it is chained through +0x40 while in the pool.
struct Object_1407B2B00
{
    char unk0x00[0x08];
    char tValue[0x10];                      // 0x08
    Node_1407B2B90 tHook;                   // 0x18
    char unk0x38[0x08];
    Object_1407B2B00* pNextFree;              // 0x40
};

struct Pool_1407AFFD0
{
    Object_1407B2B00* pFree;                  // 0x00
    char unk0x08[0x08];
    unsigned int nLive;                     // 0x10
    unsigned int nFree;                     // 0x14
    char unk0x18[0x10];
    unsigned short nMaxFree;                // 0x28
};

struct Tree_1407AFFD0
{
    Node_1407B2B90 tHeader;                 // root, leftmost, rightmost

    bool Empty() const
    {
        return tHeader.pLeft == &tHeader && tHeader.pRight == &tHeader;
    }
    void UnlinkAll()
    {
        Node_1407B2B90* pNode = tHeader.pParent;
        while (pNode)
        {
            sub_00000001407B2B90(this, pNode->pLeft);
            Node_1407B2B90* pNext = pNode->pRight;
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

struct RBNode_1407AFBB0;
struct Tree_140B4A8F0
{
    RBNode_1407AFBB0* pRoot;        // 0x00
    RBNode_1407AFBB0* pLeftmost;    // 0x08
    RBNode_1407AFBB0* pRightmost;   // 0x10
};
struct Key_1407AF550;
struct Map_1407AF550 : Tree_140B4A8F0
{
    unsigned long long Erase(const Key_1407AF550* pKey);   // 0x00000001407AF550
};
Object_1407B2B00* sub_00000001407B2B00(Object_1407B2B00* pObject);   // 0x00000001407B2B00

struct Set_1407AFFD0
{
    Pool_1407AFFD0* pPool;                  // 0x00
    char unk0x08[0x08];
    Tree_1407AFFD0 tTree;                   // 0x10

    void Release(Object_1407B2B00* pItem)
    {
        Pool_1407AFFD0* p = pPool;
        --p->nLive;
        if (p->nFree >= p->nMaxFree)
        {
            if (pItem)
                sub_00000001407B2B00(pItem);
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
// 0x00000001407AFFD0
Set_1407AFFD0* sub_00000001407AFFD0(Set_1407AFFD0* pThis)
{
    while (!pThis->tTree.Empty())
    {
        Object_1407B2B00* pItem = reinterpret_cast<Object_1407B2B00*>(reinterpret_cast<char*>(pThis->tTree.tHeader.pLeft) - 0x18);
        reinterpret_cast<Map_1407AF550*>(&pThis->tTree)->Erase(reinterpret_cast<const Key_1407AF550*>(pItem->tValue));
        pThis->Release(pItem);
    }
    Tree_1407AFFD0& tTree = pThis->tTree;
    Node_1407B2B90* pNode = tTree.tHeader.pParent;
    while (pNode)
    {
        sub_00000001407B2B90(&tTree, pNode->pLeft);
        Node_1407B2B90* pNext = pNode->pRight;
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
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    if (pThis)
        pAllocator->Free(pThis);
    return pThis;
}
