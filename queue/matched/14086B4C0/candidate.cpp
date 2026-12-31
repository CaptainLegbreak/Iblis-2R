// The tree's insert-position search with a hint: the parent and the link for a new key, or the existing node and null.
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0* pLeft;              // 0x08
    TreeNode_1400A00B0* pRight;             // 0x10
    bool bIsNil;                            // 0x18
};

struct TreeNode_14086B4C0 : TreeNode_1400A00B0
{
    signed char nKey;                       // 0x20
};

struct Position_14086B4C0
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0** ppLink;            // 0x08

    Position_14086B4C0(TreeNode_1400A00B0* pParent_, TreeNode_1400A00B0** ppLink_) : pParent(pParent_), ppLink(ppLink_) {}
};

struct Iterator_14086B4C0
{
    TreeNode_1400A00B0* pNode;              // 0x00
};

struct Tree_14086B4C0
{
    TreeNode_1400A00B0 tHeader;             // 0x00  parent: the root, left: the first node, right: the last node
    unsigned long long nSize;               // 0x20

    Position_14086B4C0 FindHintPosition(Iterator_14086B4C0 tHint, const signed char& tKey);
};

extern Tree_14086B4C0 g_0000000141FA1028;   // 0x0000000141FA1028
// iblis: differs the whole tree with its header and count; other units name the part they use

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

inline TreeNode_1400A00B0* Next_14086B4C0(TreeNode_1400A00B0* pNode)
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

inline signed char Key_14086B4C0(const TreeNode_1400A00B0* pNode)
{
    return static_cast<const TreeNode_14086B4C0*>(pNode)->nKey;
}

inline Position_14086B4C0 FindPosition_14086B4C0(const signed char& nKey)
{
    TreeNode_1400A00B0* pParent = &g_0000000141FA1028.tHeader;
    TreeNode_1400A00B0* pNode = g_0000000141FA1028.tHeader.pParent;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = nKey < Key_14086B4C0(pNode);
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    if (!bLess)
    {
        if (Key_14086B4C0(pParent) < nKey)
            return Position_14086B4C0(pParent, &pParent->pRight);
        return Position_14086B4C0(pParent, nullptr);
    }
    if (pParent == g_0000000141FA1028.tHeader.pLeft)
        return Position_14086B4C0(pParent, &pParent->pLeft);
    TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pParent);
    if (Key_14086B4C0(pPrevious) < nKey)
        return Position_14086B4C0(pParent, &pParent->pLeft);
    return Position_14086B4C0(pPrevious, nullptr);
}

// 0x000000014086B4C0
Position_14086B4C0 Tree_14086B4C0::FindHintPosition(Iterator_14086B4C0 tHint, const signed char& nKey)
{
    TreeNode_1400A00B0* const pHint = tHint.pNode;
    if (g_0000000141FA1028.nSize == 0)
        return Position_14086B4C0(&g_0000000141FA1028.tHeader, &g_0000000141FA1028.tHeader.pLeft);
    if (pHint == g_0000000141FA1028.tHeader.pLeft)
    {
        if (nKey < Key_14086B4C0(pHint))
            return Position_14086B4C0(g_0000000141FA1028.tHeader.pLeft, &g_0000000141FA1028.tHeader.pLeft->pLeft);
    }
    else if (pHint == &g_0000000141FA1028.tHeader)
    {
        if (Key_14086B4C0(g_0000000141FA1028.tHeader.pRight) < nKey)
            return Position_14086B4C0(g_0000000141FA1028.tHeader.pRight, &g_0000000141FA1028.tHeader.pRight->pRight);
    }
    else if (nKey < Key_14086B4C0(pHint))
    {
        TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pHint);
        if (Key_14086B4C0(pPrevious) < nKey)
        {
            if (!pPrevious->pRight)
                return Position_14086B4C0(pPrevious, &pPrevious->pRight);
            return Position_14086B4C0(pHint, &pHint->pLeft);
        }
    }
    else if (Key_14086B4C0(pHint) < nKey)
    {
        TreeNode_1400A00B0* pNext = Next_14086B4C0(pHint);
        if (pNext == &g_0000000141FA1028.tHeader || nKey < Key_14086B4C0(pNext))
        {
            if (!pHint->pRight)
                return Position_14086B4C0(pHint, &pHint->pRight);
            return Position_14086B4C0(pNext, &pNext->pLeft);
        }
    }
    return FindPosition_14086B4C0(nKey);
}
