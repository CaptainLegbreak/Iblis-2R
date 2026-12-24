// Finds where a key belongs in an ordered map: the parent and the link to fill, or the node that already has the key.
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
// Steps back to the previous node. Defined here, static, so that its registers are known, as LTCG knew them.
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

extern int g_0000000141DDF170[];   // 0x0000000141DDF170

struct Key_1400A5D20
{
    short nUnknown0;                        // 0x00
    short nIndex;                           // 0x02
    int nValue4;                            // 0x04
    int nValue8;                            // 0x08
};
// Orders by the last value, then the middle one, then the rank that the table gives the index.
static __forceinline bool Less_1400A5D20(const Key_1400A5D20& a, const Key_1400A5D20& b)
{
    if (a.nValue8 != b.nValue8)
        return a.nValue8 < b.nValue8;
    if (a.nValue4 != b.nValue4)
        return a.nValue4 < b.nValue4;
    return a.nIndex >= 0 && b.nIndex >= 0 && g_0000000141DDF170[a.nIndex] >= 0 && g_0000000141DDF170[a.nIndex] < g_0000000141DDF170[b.nIndex];
}

struct Node_1400A5D20
{
    Node_1400A5D20* pParent;                // 0x00
    Node_1400A5D20* pLeft;                  // 0x08
    Node_1400A5D20* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    alignas(8) Key_1400A5D20 tKey;          // 0x20
};
struct Position_1400A5D20
{
    Node_1400A5D20* pNode;                  // 0x00
    Node_1400A5D20** ppLink;                // 0x08

    __forceinline Position_1400A5D20(Node_1400A5D20* p, Node_1400A5D20** pp) : pNode(p), ppLink(pp) {}
};
struct Map_1400A5D20
{
    Node_1400A5D20* pRoot;                  // 0x00
    Node_1400A5D20* pLeftmost;              // 0x08

    Position_1400A5D20 sub_00000001400A5D20(const Key_1400A5D20& tKey);
};

// 0x00000001400A5D20
Position_1400A5D20 Map_1400A5D20::sub_00000001400A5D20(const Key_1400A5D20& tKey)
{
    Node_1400A5D20* pParent = (Node_1400A5D20*)this;
    Node_1400A5D20* pNode = pRoot;
    bool bLess = true;
    {
        while (pNode)
        {
            pParent = pNode;
            bLess = Less_1400A5D20(tKey, pNode->tKey);
            pNode = bLess ? pNode->pLeft : pNode->pRight;
        }
        if (!bLess)
        {
            if (Less_1400A5D20(pParent->tKey, tKey))
                return Position_1400A5D20{pParent, &pParent->pRight};
            return Position_1400A5D20{pParent, nullptr};
        }
    }
    if (pParent == pLeftmost)
        return Position_1400A5D20{pParent, &pParent->pLeft};
    Node_1400A5D20* pPrevious = (Node_1400A5D20*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
    if (Less_1400A5D20(pPrevious->tKey, tKey))
        return Position_1400A5D20{pParent, &pParent->pLeft};
    return Position_1400A5D20{pPrevious, nullptr};
}
