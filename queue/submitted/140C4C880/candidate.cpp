// The tree's insert-position search with a hint: the parent and the link for a new key, or the existing node and null.
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0* pLeft;              // 0x08
    TreeNode_1400A00B0* pRight;             // 0x10
    bool bIsNil;                            // 0x18
};

struct TreeNode_140C4C880 : TreeNode_1400A00B0
{
    int nKey;                               // 0x20
};

struct Position_140C4C880
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0** ppLink;            // 0x08

    Position_140C4C880(TreeNode_1400A00B0* pParent_, TreeNode_1400A00B0** ppLink_) : pParent(pParent_), ppLink(ppLink_) {}
};

struct Iterator_140C4C880
{
    TreeNode_1400A00B0* pNode;              // 0x00
};

struct Tree_140C4C880
{
    TreeNode_1400A00B0 tHeader;             // 0x00  parent: the root, left: the first node, right: the last node
    unsigned long long nSize;               // 0x20

    Position_140C4C880 FindHintPosition(Iterator_140C4C880 tHint, const int& tKey);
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

inline TreeNode_1400A00B0* Next_140C4C880(TreeNode_1400A00B0* pNode)
{
    if (pNode->pRight)
    {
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

inline int Key_140C4C880(const TreeNode_1400A00B0* pNode)
{
    return static_cast<const TreeNode_140C4C880*>(pNode)->nKey;
}

inline Position_140C4C880 FindPosition_140C4C880(Tree_140C4C880* pTree, const int& nKey)
{
    TreeNode_1400A00B0* pParent = &pTree->tHeader;
    TreeNode_1400A00B0* pNode = pTree->tHeader.pParent;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = nKey < Key_140C4C880(pNode);
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    if (!bLess)
    {
        if (Key_140C4C880(pParent) < nKey)
            return Position_140C4C880(pParent, &pParent->pRight);
        return Position_140C4C880(pParent, nullptr);
    }
    if (pParent == pTree->tHeader.pLeft)
        return Position_140C4C880(pParent, &pParent->pLeft);
    TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pParent);
    if (Key_140C4C880(pPrevious) < nKey)
        return Position_140C4C880(pParent, &pParent->pLeft);
    return Position_140C4C880(pPrevious, nullptr);
}

// 0x0000000140C4C880
Position_140C4C880 Tree_140C4C880::FindHintPosition(Iterator_140C4C880 tHint, const int& nKey)
{
    TreeNode_1400A00B0* const pHint = tHint.pNode;
    if (nSize == 0)
        return Position_140C4C880(&tHeader, &tHeader.pLeft);
    if (pHint == tHeader.pLeft)
    {
        if (nKey < Key_140C4C880(pHint))
            return Position_140C4C880(tHeader.pLeft, &tHeader.pLeft->pLeft);
    }
    else if (pHint == &tHeader)
    {
        if (Key_140C4C880(tHeader.pRight) < nKey)
            return Position_140C4C880(tHeader.pRight, &tHeader.pRight->pRight);
    }
    else if (nKey < Key_140C4C880(pHint))
    {
        TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pHint);
        if (Key_140C4C880(pPrevious) < nKey)
        {
            if (!pPrevious->pRight)
                return Position_140C4C880(pPrevious, &pPrevious->pRight);
            return Position_140C4C880(pHint, &pHint->pLeft);
        }
    }
    else if (Key_140C4C880(pHint) < nKey)
    {
        TreeNode_1400A00B0* pNext = Next_140C4C880(pHint);
        if (pNext == &tHeader || nKey < Key_140C4C880(pNext))
        {
            if (!pHint->pRight)
                return Position_140C4C880(pHint, &pHint->pRight);
            return Position_140C4C880(pNext, &pNext->pLeft);
        }
    }
    return FindPosition_140C4C880(this, nKey);
}
