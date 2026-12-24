struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct RBTree_1407AF620
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_1407AFBB0* sub_00000001407AF620(RBTree_1407AF620* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001407AF620

struct TreeNode;
void sub_00000001400E8110(void* pTree, TreeNode* pNode);   // 0x00000001400E8110

// A node keyed by a time in seconds.
struct TimeNode_141480760 : RBNode_1407AFBB0
{
    unsigned long long nTime;               // 0x20
};

// erase(first, last): clears the whole tree when the range is all of it, otherwise unlinks the nodes one by one.
inline void EraseRange_141480760(RBTree_1407AF620* pTree, RBNode_1407AFBB0* pFirst, RBNode_1407AFBB0* pLast)
{
    RBNode_1407AFBB0* pHead = (RBNode_1407AFBB0*)pTree;
    if (pFirst == pTree->pLeftmost && pLast == pHead)
    {
        for (RBNode_1407AFBB0* p = pTree->pRoot; p; )
        {
            sub_00000001400E8110(pTree, (TreeNode*)p->pLeft);
            RBNode_1407AFBB0* pNext = p->pRight;
            sub_0000000140B3AC60()->Free(p);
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
        RBNode_1407AFBB0* pNext;
        RBNode_1407AFBB0* pX = pFirst;
        if (pX->pRight)
        {
            pNext = pX->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        }
        else
        {
            RBNode_1407AFBB0* pY = pX->pParent;
            while (pX == pY->pRight)
            {
                pX = pY;
                pY = pY->pParent;
            }
            pNext = pX->pRight != pY ? pY : pX;
        }
        sub_00000001407AF620(pTree, pFirst);
        pFirst = pNext;
    }
}

// upper_bound(nTime).
inline RBNode_1407AFBB0* UpperBound_141480760(RBTree_1407AF620* pTree, unsigned long long nTime)
{
    RBNode_1407AFBB0* pBound = (RBNode_1407AFBB0*)pTree;
    for (RBNode_1407AFBB0* p = pTree->pRoot; p; )
    {
        if (nTime < static_cast<TimeNode_141480760*>(p)->nTime)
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

struct Owner_141480760
{
    void* pVtbl;                            // 0x00
    RBTree_1407AF620 tEntries;              // 0x08

    void sub_0000000141480760(unsigned long long nNowMs);
};

// Drops every entry whose time (in seconds) is not after nNowMs / 1000.
// 0x0000000141480760
void Owner_141480760::sub_0000000141480760(unsigned long long nNowMs)
{
    RBTree_1407AF620* pTree = &tEntries;
    unsigned long long nNow = nNowMs / 1000;
    RBNode_1407AFBB0* pLast = UpperBound_141480760(pTree, nNow);
    EraseRange_141480760(pTree, tEntries.pLeftmost, pLast);
}
