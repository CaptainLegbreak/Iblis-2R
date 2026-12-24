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

// What the tree is keyed by: ordered by the number at 0x60, then by the one at 0x5C.
struct Key_140AA0FD0
{
    unsigned char pad00[0x5C];
    unsigned int n5C;                       // 0x5C
    int n60;                                // 0x60
};

// Below zero when the first comes before the second: the larger numbers do.
inline int Compare_140AA0FD0(const Key_140AA0FD0* pA, const Key_140AA0FD0* pB)
{
    if (pA->n60 != pB->n60)
        return pA->n60 > pB->n60 ? -1 : 1;
    if (pA->n5C != pB->n5C)
        return pA->n5C > pB->n5C ? -1 : 1;
    return 0;
}

inline bool Before_140AA0FD0(const Key_140AA0FD0* pA, const Key_140AA0FD0* pB)
{
    return Compare_140AA0FD0(pA, pB) < 0;
}

struct KeyNode_140AA0FD0 : RBNode_1407AFBB0
{
    Key_140AA0FD0* pKey;                    // 0x20
};

// erase(first, last): clears the whole tree when the range is all of it, otherwise unlinks the nodes one by one.
inline void EraseRange_140AA0FD0(RBTree_1407AF620* pTree, RBNode_1407AFBB0* pFirst, RBNode_1407AFBB0* pLast)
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

// The node after pX in key order.
inline RBNode_1407AFBB0* Next_140AA0FD0(RBNode_1407AFBB0* pX)
{
    if (pX->pRight)
    {
        RBNode_1407AFBB0* pNext = pX->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
        return pNext;
    }
    RBNode_1407AFBB0* pY = pX->pParent;
    while (pX == pY->pRight)
    {
        pX = pY;
        pY = pY->pParent;
    }
    return pX->pRight != pY ? pY : pX;
}

struct Range_140AA0FD0
{
    RBNode_1407AFBB0* pFirst;
    RBNode_1407AFBB0* pLast;
};

// equal_range(pKey): the one node with that key and the one after it, or an empty range.
inline void EqualRange_140AA0FD0(Range_140AA0FD0& tOut, RBTree_1407AF620* pTree, Key_140AA0FD0* const& pKey)
{
    RBNode_1407AFBB0* p = pTree->pRoot;
    RBNode_1407AFBB0* pBound = (RBNode_1407AFBB0*)pTree;
    while (p)
    {
        if (Before_140AA0FD0(static_cast<KeyNode_140AA0FD0*>(p)->pKey, pKey))
        {
            p = p->pRight;
        }
        else if (Before_140AA0FD0(pKey, static_cast<KeyNode_140AA0FD0*>(p)->pKey))
        {
            pBound = p;
            p = p->pLeft;
        }
        else
        {
            tOut.pFirst = p;
            tOut.pLast = Next_140AA0FD0(p);
            return;
        }
    }
    tOut.pFirst = pBound;
    tOut.pLast = pBound;
}

// Erases the entry with the given key and returns how many were removed.
// 0x0000000140AA0FD0
unsigned long long sub_0000000140AA0FD0(RBTree_1407AF620* pTree, Key_140AA0FD0* const& pKey)
{
    Range_140AA0FD0 tRange;
    EqualRange_140AA0FD0(tRange, pTree, pKey);
    unsigned long long nBefore = pTree->nCount;
    EraseRange_140AA0FD0(pTree, tRange.pFirst, tRange.pLast);
    return nBefore - pTree->nCount;
}
