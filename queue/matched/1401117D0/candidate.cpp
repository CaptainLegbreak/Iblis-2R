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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Link_1401117D0
{
    int nId;                                    // 0x00
    Link_1401117D0* pNext;                      // 0x08
};

struct LinkList_1401117D0
{
    Link_1401117D0* pHead;                      // 0x00
};

struct Unit_00000001400E7DA0
{
    char aUnk000[0x48];
    int nId;                                    // 0x48
    char aUnk04C[0x70 - 0x4C];
    LinkList_1401117D0* pLinks;                 // 0x70
    Link_1401117D0* pNodes;                   // 0x78
    char aUnk080[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;                      // 0x148
};

extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628

static __forceinline Unit_00000001400E7DA0* FindUnit_00000001400E7DA0(int nId)
{
    for (Unit_00000001400E7DA0* pNode = g_0000000141DE5628; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return pNode;
        for (Link_1401117D0* pAlias = pNode->pNodes; pAlias; pAlias = pAlias->pNext)
        {
            if (pAlias->nId == nId)
                return pNode;
        }
    }
    return nullptr;
}

static __forceinline bool HasLink_1401117D0(int nId, int nOther)
{
    Unit_00000001400E7DA0* pNode = FindUnit_00000001400E7DA0(nId);
    if (!pNode || !pNode->pLinks)
        return false;
    for (Link_1401117D0* pLink = pNode->pLinks->pHead; pLink; pLink = pLink->pNext)
    {
        if (pLink->nId == nOther)
            return true;
    }
    return false;
}

// 0x00000001401117D0
void sub_00000001401117D0(int nId, int nOther)
{
    if (nId == -1)
        return;
    Unit_00000001400E7DA0* pNode = FindUnit_00000001400E7DA0(nId);
    if (!pNode)
        return;
    LinkList_1401117D0* pList = pNode->pLinks;
    if (!pList || nId == nOther || HasLink_1401117D0(nId, nOther))
        return;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pfAlloc = pAllocator->pVtbl->pfAlloc;
    Link_1401117D0* pLink = (Link_1401117D0*)pfAlloc(pAllocator, sizeof(Link_1401117D0), 16);
    *pLink = {};
    pLink->nId = nOther;
    pLink->pNext = pList->pHead;
    pList->pHead = pLink;
}
