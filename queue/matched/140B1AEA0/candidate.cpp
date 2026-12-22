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

// What the tree is keyed by: ordered by the number at 0x60, then by the one at 0x5C.
struct Key_140B1AEA0
{
    unsigned char pad00[0x5C];
    unsigned int n5C;                       // 0x5C
    int n60;                                // 0x60
};

// Below zero when the first comes before the second: the larger numbers do.
inline int Compare_140B1AEA0(const Key_140B1AEA0* pA, const Key_140B1AEA0* pB)
{
    if (pA->n60 != pB->n60)
        return pA->n60 > pB->n60 ? -1 : 1;
    if (pA->n5C != pB->n5C)
        return pA->n5C > pB->n5C ? -1 : 1;
    return 0;
}

inline bool Before_140B1AEA0(const Key_140B1AEA0* pA, const Key_140B1AEA0* pB)
{
    return Compare_140B1AEA0(pA, pB) < 0;
}

struct KeyNode_140B1AEA0 : RBNode_140820CD0
{
    Key_140B1AEA0* pKey;                    // 0x20
};

// erase(first, last): clears the whole tree when the range is all of it, otherwise unlinks the nodes one by one.
inline void EraseRange_140B1AEA0(RBTree_140820740* pTree, RBNode_140820CD0* pFirst, RBNode_140820CD0* pLast)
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

// The node after pX in key order.
inline RBNode_140820CD0* Next_140B1AEA0(RBNode_140820CD0* pX)
{
    if (pX->pRight)
    {
        RBNode_140820CD0* pNext = pX->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
        return pNext;
    }
    RBNode_140820CD0* pY = pX->pParent;
    while (pX == pY->pRight)
    {
        pX = pY;
        pY = pY->pParent;
    }
    return pX->pRight != pY ? pY : pX;
}

struct Range_140B1AEA0
{
    RBNode_140820CD0* pFirst;
    RBNode_140820CD0* pLast;
};

// equal_range(pKey): the one node with that key and the one after it, or an empty range.
inline void EqualRange_140B1AEA0(Range_140B1AEA0& tOut, RBTree_140820740* pTree, Key_140B1AEA0* const& pKey)
{
    RBNode_140820CD0* p = pTree->pRoot;
    RBNode_140820CD0* pBound = (RBNode_140820CD0*)pTree;
    while (p)
    {
        if (Before_140B1AEA0(static_cast<KeyNode_140B1AEA0*>(p)->pKey, pKey))
        {
            p = p->pRight;
        }
        else if (Before_140B1AEA0(pKey, static_cast<KeyNode_140B1AEA0*>(p)->pKey))
        {
            pBound = p;
            p = p->pLeft;
        }
        else
        {
            tOut.pFirst = p;
            tOut.pLast = Next_140B1AEA0(p);
            return;
        }
    }
    tOut.pFirst = pBound;
    tOut.pLast = pBound;
}

// Erases the entry with the given key and returns how many were removed.
// 0x0000000140B1AEA0
unsigned long long sub_0000000140B1AEA0(RBTree_140820740* pTree, Key_140B1AEA0* const& pKey)
{
    Range_140B1AEA0 tRange;
    EqualRange_140B1AEA0(tRange, pTree, pKey);
    unsigned long long nBefore = pTree->nCount;
    EraseRange_140B1AEA0(pTree, tRange.pFirst, tRange.pLast);
    return nBefore - pTree->nCount;
}
