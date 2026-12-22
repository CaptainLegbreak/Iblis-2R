// 0x0000000140C6A5F0  finds where a key would be inserted in the global tree, using an iterator hint first
// (the tree whose insert rebalance is 0x140C6ABD0)

struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;    // 0x00
    TreeNode_1400B0EC0* pLeft;      // 0x08
    TreeNode_1400B0EC0* pRight;     // 0x10
    char bIsNil;                    // 0x18  the colour: 0 red, 1 black
    unsigned char pad19[7];
    unsigned int nKey;              // 0x20
};
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

// The tree's header node: root, leftmost and rightmost in its links, then the node count.
struct Global_1415CB160 { void* pHead; };
extern Global_1415CB160 g_0000000141E57AD8;   // 0x0000000141E57AD8

struct InsertPos_140C6A5F0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0** ppLink;
};

// The tree is the one global above: LTCG folded `this` to it, so the code reads the global.
struct Tree_140C6A5F0
{
    static TreeNode_1400B0EC0* Head() { return (TreeNode_1400B0EC0*)&g_0000000141E57AD8; }
    static unsigned long long Count() { return *(unsigned long long*)((char*)&g_0000000141E57AD8 + 0x20); }

    static TreeNode_1400B0EC0* Increment(TreeNode_1400B0EC0* pNode)
    {
        if (pNode->pRight)
        {
            pNode = pNode->pRight;
            while (pNode->pLeft)
                pNode = pNode->pLeft;
        }
        else
        {
            TreeNode_1400B0EC0* pUp = pNode->pParent;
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

    static InsertPos_140C6A5F0 FindInsertPos(unsigned int nKey)
    {
        TreeNode_1400B0EC0* pX = Head()->pParent;
        TreeNode_1400B0EC0* pY = Head();
        bool bLess = true;
        while (pX)
        {
            pY = pX;
            bLess = nKey < pX->nKey;
            pX = bLess ? pX->pLeft : pX->pRight;
        }
        TreeNode_1400B0EC0* pJ = pY;
        if (bLess)
        {
            if (pJ == Head()->pLeft)
                return { pY, &pY->pLeft };
            pJ = sub_00000001400B0EC0(pJ);
        }
        if (pJ->nKey < nKey)
            return { pY, bLess ? &pY->pLeft : &pY->pRight };
        return { pJ, nullptr };
    }

    InsertPos_140C6A5F0 GetInsertPos(TreeNode_1400B0EC0* pHint, const unsigned int& nKey);
};

// 0x0000000140C6A5F0
InsertPos_140C6A5F0 Tree_140C6A5F0::GetInsertPos(TreeNode_1400B0EC0* pHint, const unsigned int& nKey)
{
    if (Count() == 0)
        return { Head(), &Head()->pLeft };
    const unsigned int nValue = nKey;
    if (pHint == Head()->pLeft)
    {
        if (nValue < pHint->nKey)
            return { pHint, &pHint->pLeft };
    }
    else if (pHint == Head())
    {
        TreeNode_1400B0EC0* pLast = Head()->pRight;
        if (pLast->nKey < nValue)
            return { pLast, &pLast->pRight };
    }
    else if (nValue < pHint->nKey)
    {
        TreeNode_1400B0EC0* pPrev = sub_00000001400B0EC0(pHint);
        if (pPrev->nKey < nValue)
        {
            if (!pPrev->pRight)
                return { pPrev, &pPrev->pRight };
            return { pHint, &pHint->pLeft };
        }
    }
    else if (pHint->nKey < nValue)
    {
        TreeNode_1400B0EC0* pNext = Increment(pHint);
        if (pNext == Head() || nValue < pNext->nKey)
        {
            if (!pHint->pRight)
                return { pHint, &pHint->pRight };
            return { pNext, &pNext->pLeft };
        }
    }
    return FindInsertPos(nValue);
}
