// iblis: std:c++17
// Sets a float on a node's record and on each child's record, then recurses into every child that has a live
// node; the node comes in as a strong reference that this call releases.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pDest);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_140894690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();             // 0x10
    virtual void DeleteThis();          // 0x18
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

inline bool IncrementIfNonZero_140894690(RefCount_140894690* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Node_140894690;

struct WeakNode_140894690;

struct SharedNode_140894690
{
    Node_140894690* p;
    RefCount_140894690* pRep;

    explicit SharedNode_140894690(const WeakNode_140894690& tWeak);
    SharedNode_140894690(SharedNode_140894690&& o) : p(o.p), pRep(o.pRep)
    {
        o.p = nullptr;
        o.pRep = nullptr;
    }

    SharedNode_140894690(Node_140894690* pNode, RefCount_140894690* pR) : p(pNode), pRep(pR) {}
    ~SharedNode_140894690()
    {
        if (pRep)
            pRep->Release();
    }
};

struct WeakNode_140894690
{
    Node_140894690* p;
    RefCount_140894690* pRep;
};

inline SharedNode_140894690::SharedNode_140894690(const WeakNode_140894690& tWeak) : p(tWeak.p), pRep(tWeak.pRep)
{
    if (pRep && !IncrementIfNonZero_140894690(pRep))
        p = nullptr;
}

struct Node_140894690
{
    char pad00[0x10];
    unsigned int* pChildren;            // 0x10
    unsigned long long nChildren;       // 0x18
    char pad20[0x88];
    unsigned int nId;                   // 0xA8
};

struct Record_1404C0080;
Record_1404C0080* sub_00000001404C0080(void* pSource, unsigned int nHandle);   // 0x00000001404C0080
struct Pool_14051EBB0;
struct Registry_14051EBB0
{
    Pool_14051EBB0& Assure();   // 0x000000014051EBB0
};

struct Item_140894690
{
    char pad000[0x278];
    WeakNode_140894690 tNode;           // 0x278
    char pad288[0x08];
};

struct Table_140894690
{
    char pad00[0x08];
    unsigned int** ppPages;
    unsigned int** ppPagesEnd;
    char pad18[0x38 - 0x18];
    Item_140894690* pItems;             // 0x38

    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return ppPages[((unsigned long long)nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct Value_140894690
{
    int n0;
    float f4;
};

// 0x0000000140894690
void sub_0000000140894690(SharedNode_140894690 tNode, void* pRegistry, float fValue)
{
    Node_140894690* pNode = tNode.p;
    if (!pNode)
        return;
    ((Value_140894690*)sub_00000001404C0080(pRegistry, pNode->nId))->f4 = fValue;
    for (unsigned int* p = tNode.p->pChildren, *pEnd = p + tNode.p->nChildren; p != pEnd; ++p)
    {
        unsigned int nChild = *p;
        ((Value_140894690*)sub_00000001404C0080(pRegistry, nChild))->f4 = fValue;
        Table_140894690* pTable = (Table_140894690*)&((Registry_14051EBB0*)pRegistry)->Assure();
        if (pTable->Contains(nChild))
        {
            if (Item_140894690* pItem = &pTable->pItems[pTable->SparseRef(nChild)])
                sub_0000000140894690(SharedNode_140894690(pItem->tNode), pRegistry, fValue);
        }
    }
}
