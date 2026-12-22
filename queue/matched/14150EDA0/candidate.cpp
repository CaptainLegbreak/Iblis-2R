struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct RBTree_140820740
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_140820CD0* sub_0000000140820740(RBTree_140820740* pTree, RBNode_140820CD0* pZ);   // 0x0000000140820740

struct TreeNode;
void sub_00000001401047C0(void* pTree, TreeNode* pNode);   // 0x00000001401047C0

// A node keyed by a time in seconds.
struct TimeNode_14150EDA0 : RBNode_140820CD0
{
    unsigned long long nTime;               // 0x20
};

// erase(first, last): clears the whole tree when the range is all of it, otherwise unlinks the nodes one by one.
inline void EraseRange_14150EDA0(RBTree_140820740* pTree, RBNode_140820CD0* pFirst, RBNode_140820CD0* pLast)
{
    RBNode_140820CD0* pHead = (RBNode_140820CD0*)pTree;
    if (pFirst == pTree->pLeftmost && pLast == pHead)
    {
        for (RBNode_140820CD0* p = pTree->pRoot; p; )
        {
            sub_00000001401047C0(pTree, (TreeNode*)p->pLeft);
            RBNode_140820CD0* pNext = p->pRight;
            sub_0000000140BB4BD0()->Free(p);
            p = pNext;
        }
        pTree->pLeftmost = pHead;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pHead;
        return;
    }
    while (pFirst != pLast)
    {
        RBNode_140820CD0* pNext;
        RBNode_140820CD0* pX = pFirst;
        if (pX->pRight)
        {
            pNext = pX->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        }
        else
        {
            RBNode_140820CD0* pY = pX->pParent;
            while (pX == pY->pRight)
            {
                pX = pY;
                pY = pY->pParent;
            }
            pNext = pX->pRight != pY ? pY : pX;
        }
        sub_0000000140820740(pTree, pFirst);
        pFirst = pNext;
    }
}

// upper_bound(nTime).
inline RBNode_140820CD0* UpperBound_14150EDA0(RBTree_140820740* pTree, unsigned long long nTime)
{
    RBNode_140820CD0* pBound = (RBNode_140820CD0*)pTree;
    for (RBNode_140820CD0* p = pTree->pRoot; p; )
    {
        if (nTime < static_cast<TimeNode_14150EDA0*>(p)->nTime)
        {
            pBound = p;
            p = p->pLeft;
        }
        else
        {
            p = p->pRight;
        }
    }
    return pBound;
}

struct Owner_14150EDA0
{
    void* pVtbl;                            // 0x00
    RBTree_140820740 tEntries;              // 0x08

    void sub_000000014150EDA0(unsigned long long nNowMs);
};

// Drops every entry whose time (in seconds) is not after nNowMs / 1000.
// 0x000000014150EDA0
void Owner_14150EDA0::sub_000000014150EDA0(unsigned long long nNowMs)
{
    RBTree_140820740* pTree = &tEntries;
    unsigned long long nNow = nNowMs / 1000;
    RBNode_140820CD0* pLast = UpperBound_14150EDA0(pTree, nNow);
    EraseRange_14150EDA0(pTree, tEntries.pLeftmost, pLast);
}
