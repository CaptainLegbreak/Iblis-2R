// The tree's insert-position search with a hint: the parent and the link for a new key, or the existing node and null.
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0* pLeft;              // 0x08
    TreeNode_1400A00B0* pRight;             // 0x10
    bool bIsNil;                            // 0x18
};

struct TreeNode_140C05E30 : TreeNode_1400A00B0
{
    unsigned int nKey;                      // 0x20
};

struct Position_140C05E30
{
    TreeNode_1400A00B0* pParent;            // 0x00
    TreeNode_1400A00B0** ppLink;            // 0x08

    Position_140C05E30(TreeNode_1400A00B0* pParent_, TreeNode_1400A00B0** ppLink_) : pParent(pParent_), ppLink(ppLink_) {}
};

struct Iterator_140C05E30
{
    TreeNode_1400A00B0* pNode;              // 0x00
};

struct Tree_140C05E30
{
    TreeNode_1400A00B0 tHeader;             // 0x00  parent: the root, left: the first node, right: the last node
    unsigned long long nSize;               // 0x20

    Position_140C05E30 FindHintPosition(Iterator_140C05E30 tHint, const unsigned int& tKey);
};

extern Tree_140C05E30 g_0000000141C2FDA8;   // 0x0000000141C2FDA8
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

inline TreeNode_1400A00B0* Next_140C05E30(TreeNode_1400A00B0* pNode)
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

inline unsigned int Key_140C05E30(const TreeNode_1400A00B0* pNode)
{
    return static_cast<const TreeNode_140C05E30*>(pNode)->nKey;
}

inline Position_140C05E30 FindPosition_140C05E30(const unsigned int& nKey)
{
    TreeNode_1400A00B0* pParent = &g_0000000141C2FDA8.tHeader;
    TreeNode_1400A00B0* pNode = g_0000000141C2FDA8.tHeader.pParent;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = nKey < Key_140C05E30(pNode);
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    if (!bLess)
    {
        if (Key_140C05E30(pParent) < nKey)
            return Position_140C05E30(pParent, &pParent->pRight);
        return Position_140C05E30(pParent, nullptr);
    }
    if (pParent == g_0000000141C2FDA8.tHeader.pLeft)
        return Position_140C05E30(pParent, &pParent->pLeft);
    TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pParent);
    if (Key_140C05E30(pPrevious) < nKey)
        return Position_140C05E30(pParent, &pParent->pLeft);
    return Position_140C05E30(pPrevious, nullptr);
}

// 0x0000000140C05E30
Position_140C05E30 Tree_140C05E30::FindHintPosition(Iterator_140C05E30 tHint, const unsigned int& nKey)
{
    TreeNode_1400A00B0* const pHint = tHint.pNode;
    if (g_0000000141C2FDA8.nSize == 0)
        return Position_140C05E30(&g_0000000141C2FDA8.tHeader, &g_0000000141C2FDA8.tHeader.pLeft);
    if (pHint == g_0000000141C2FDA8.tHeader.pLeft)
    {
        if (nKey < Key_140C05E30(pHint))
            return Position_140C05E30(g_0000000141C2FDA8.tHeader.pLeft, &g_0000000141C2FDA8.tHeader.pLeft->pLeft);
    }
    else if (pHint == &g_0000000141C2FDA8.tHeader)
    {
        if (Key_140C05E30(g_0000000141C2FDA8.tHeader.pRight) < nKey)
            return Position_140C05E30(g_0000000141C2FDA8.tHeader.pRight, &g_0000000141C2FDA8.tHeader.pRight->pRight);
    }
    else if (nKey < Key_140C05E30(pHint))
    {
        TreeNode_1400A00B0* pPrevious = sub_00000001400A00B0(pHint);
        if (Key_140C05E30(pPrevious) < nKey)
        {
            if (!pPrevious->pRight)
                return Position_140C05E30(pPrevious, &pPrevious->pRight);
            return Position_140C05E30(pHint, &pHint->pLeft);
        }
    }
    else if (Key_140C05E30(pHint) < nKey)
    {
        TreeNode_1400A00B0* pNext = Next_140C05E30(pHint);
        if (pNext == &g_0000000141C2FDA8.tHeader || nKey < Key_140C05E30(pNext))
        {
            if (!pHint->pRight)
                return Position_140C05E30(pHint, &pHint->pRight);
            return Position_140C05E30(pNext, &pNext->pLeft);
        }
    }
    return FindPosition_140C05E30(nKey);
}
