// 0x0000000140BEF1A0  finds where a key would be inserted in the global tree, using an iterator hint first
// (the tree whose insert rebalance is 0x140BEF780)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Key_140BEF1A0
{
    unsigned int n;
    
    bool operator<(const Key_140BEF1A0& o) const { return n < o.n; }
};

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;    // 0x00
    TreeNode_1400A00B0* pLeft;      // 0x08
    TreeNode_1400A00B0* pRight;     // 0x10
    char bIsNil;                    // 0x18  the colour: 0 red, 1 black
    unsigned char pad19[7];
    Key_140BEF1A0 nKey;              // 0x20
};
// 0x00000001400A00B0
static __declspec(noinline) TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode)
{
    TreeNode_1400A00B0* pResult;
    if (!pNode->bIsNil && pNode->pParent->pParent == pNode)
    {
        pResult = pNode->pRight;
    }
    else if (pNode->pLeft)
    {
        pResult = pNode->pLeft;
        while (pResult->pRight)
            pResult = pResult->pRight;
    }
    else
    {
        while (pNode == (pResult = pNode->pParent)->pLeft)
            pNode = pResult;
    }
    return pResult;
}


// The tree's header node: root, leftmost and rightmost in its links, then the node count.
struct Global_14153C970 { void* pHead; };
extern Global_14153C970 g_0000000141D68708;   // 0x0000000141D68708

struct InsertPos_140BEF1A0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0** ppLink;

    InsertPos_140BEF1A0(TreeNode_1400A00B0* p, TreeNode_1400A00B0** pp) : pParent(p), ppLink(pp) {}
};

// The tree is the one global above: LTCG folded `this` to it, so the code reads the global.
struct Tree_140BEF1A0
{
    static TreeNode_1400A00B0* Head() { return (TreeNode_1400A00B0*)&g_0000000141D68708; }
    static unsigned long long Count() { return *(unsigned long long*)((char*)&g_0000000141D68708 + 0x20); }

    static TreeNode_1400A00B0* Increment(TreeNode_1400A00B0* pNode)
    {
        if (pNode->pRight)
        {
            _ReadWriteBarrier();
            pNode = pNode->pRight;
            while (pNode->pLeft)
                pNode = pNode->pLeft;
        }
        else
        {
            TreeNode_1400A00B0* pUp = pNode->pParent;
            while (pNode == pUp->pRight)
            {
                pNode = pUp;
                pUp = pUp->pParent;
            }
            if (pNode->pRight != pUp)
                pNode = pUp;
        }
        return pNode;
    }

    static __forceinline InsertPos_140BEF1A0 FindInsertPos(TreeNode_1400A00B0* pBegin, Key_140BEF1A0 nKey, Key_140BEF1A0 nValue)
    {
        TreeNode_1400A00B0* pX = Head()->pParent;
        TreeNode_1400A00B0* pY = Head();
        bool bLess = true;
        while (pX)
        {
            pY = pX;
            bLess = nKey < pX->nKey;
            pX = bLess ? pX->pLeft : pX->pRight;
        }
        _ReadWriteBarrier();
        if (bLess)
        {
            if (pY != pBegin)
            {
                TreeNode_1400A00B0* pJ = sub_00000001400A00B0(pY);
                if (!(pJ->nKey < nValue))
                    return InsertPos_140BEF1A0(pJ, nullptr);
            }
            return InsertPos_140BEF1A0(pY, &pY->pLeft);
        }
        _ReadWriteBarrier();
        return (pY->nKey < nValue) ? InsertPos_140BEF1A0(pY, &pY->pRight) : InsertPos_140BEF1A0(pY, nullptr);
    }
    InsertPos_140BEF1A0 GetInsertPos(TreeNode_1400A00B0* pHint, const Key_140BEF1A0& nKey);
};

// 0x0000000140BEF1A0
InsertPos_140BEF1A0 Tree_140BEF1A0::GetInsertPos(TreeNode_1400A00B0* pHint, const Key_140BEF1A0& nKey)
{
    if (Count() == 0)
        return InsertPos_140BEF1A0(Head(), &Head()->pLeft);
    const Key_140BEF1A0 nValue = nKey;
    TreeNode_1400A00B0* pBegin = Head()->pLeft;
    if (pHint == pBegin)
    {
        if (nValue < pHint->nKey)
            return InsertPos_140BEF1A0(pBegin, &pBegin->pLeft);
    }
    else if (pHint == Head())
    {
        TreeNode_1400A00B0* pLast = Head()->pRight;
        if (pLast->nKey < nValue)
            return InsertPos_140BEF1A0(pLast, &pLast->pRight);
    }
    else if (nValue < pHint->nKey)
    {
        TreeNode_1400A00B0* pPrev = sub_00000001400A00B0(pHint);
        if (pPrev->nKey < nValue)
        {
            if (!pPrev->pRight)
                return InsertPos_140BEF1A0(pPrev, &pPrev->pRight);
            return InsertPos_140BEF1A0(pHint, &pHint->pLeft);
        }
    }
    else if (pHint->nKey < nValue)
    {
        TreeNode_1400A00B0* pNext = Increment(pHint);
        if (pNext == Head() || nValue < pNext->nKey)
        {
            _ReadWriteBarrier();
            if (!pHint->pRight)
                return InsertPos_140BEF1A0(pHint, &pHint->pRight);
            return InsertPos_140BEF1A0(pNext, &pNext->pLeft);
        }
    }
    return FindInsertPos(pBegin, nValue, nValue);
}
