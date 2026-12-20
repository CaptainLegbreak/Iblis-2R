// Adds a link from the node that has an id (its own or one of its aliases) to another id, unless the
// node has no link list, the ids are the same, or the link is already there.
struct IAllocator_415AEB00;

struct IAllocator_415AEB00_VTable
{
    void* pfSlot0;
    void* (*pfAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};

struct IAllocator_415AEB00
{
    IAllocator_415AEB00_VTable* pVtbl;          // 0x00
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Link_140132EF0
{
    int nId;                                    // 0x00
    Link_140132EF0* pNext;                      // 0x08
};

struct LinkList_140132EF0
{
    Link_140132EF0* pHead;                      // 0x00
};

struct Unit_00000001400E7DA0
{
    char aUnk000[0x48];
    int nId;                                    // 0x48
    char aUnk04C[0x70 - 0x4C];
    LinkList_140132EF0* pLinks;                 // 0x70
    Link_140132EF0* pNodes;                   // 0x78
    char aUnk080[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;                      // 0x148
};

extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

static __forceinline Unit_00000001400E7DA0* FindUnit_00000001400E7DA0(int nId)
{
    for (Unit_00000001400E7DA0* pNode = g_0000000141ED4900; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return pNode;
        for (Link_140132EF0* pAlias = pNode->pNodes; pAlias; pAlias = pAlias->pNext)
        {
            if (pAlias->nId == nId)
                return pNode;
        }
    }
    return nullptr;
}

static __forceinline bool HasLink_140132EF0(int nId, int nOther)
{
    Unit_00000001400E7DA0* pNode = FindUnit_00000001400E7DA0(nId);
    if (!pNode || !pNode->pLinks)
        return false;
    for (Link_140132EF0* pLink = pNode->pLinks->pHead; pLink; pLink = pLink->pNext)
    {
        if (pLink->nId == nOther)
            return true;
    }
    return false;
}

// 0x0000000140132EF0
void sub_0000000140132EF0(int nId, int nOther)
{
    if (nId == -1)
        return;
    Unit_00000001400E7DA0* pNode = FindUnit_00000001400E7DA0(nId);
    if (!pNode)
        return;
    LinkList_140132EF0* pList = pNode->pLinks;
    if (!pList || nId == nOther || HasLink_140132EF0(nId, nOther))
        return;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    auto pfAlloc = pAllocator->pVtbl->pfAlloc;
    Link_140132EF0* pLink = (Link_140132EF0*)pfAlloc(pAllocator, sizeof(Link_140132EF0), 16);
    *pLink = {};
    pLink->nId = nOther;
    pLink->pNext = pList->pHead;
    pList->pHead = pLink;
}
