// Finds where a key belongs in an ordered map: the parent and the link to fill, or the node that already has the key.
struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
// Steps back to the previous node. Defined here, static, so that its registers are known, as LTCG knew them.
// 0x00000001400B0EC0
static __declspec(noinline) TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode)
{
    TreeNode_1400B0EC0* pResult;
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

extern int g_0000000141ECE450[];   // 0x0000000141ECE450

struct Key_1400BCC90
{
    short nUnknown0;                        // 0x00
    short nIndex;                           // 0x02
    int nValue4;                            // 0x04
    int nValue8;                            // 0x08
};
// Orders by the last value, then the middle one, then the rank that the table gives the index.
static __forceinline bool Less_1400BCC90(const Key_1400BCC90& a, const Key_1400BCC90& b)
{
    if (a.nValue8 != b.nValue8)
        return a.nValue8 < b.nValue8;
    if (a.nValue4 != b.nValue4)
        return a.nValue4 < b.nValue4;
    return a.nIndex >= 0 && b.nIndex >= 0 && g_0000000141ECE450[a.nIndex] >= 0 && g_0000000141ECE450[a.nIndex] < g_0000000141ECE450[b.nIndex];
}

struct Node_1400BCC90
{
    Node_1400BCC90* pParent;                // 0x00
    Node_1400BCC90* pLeft;                  // 0x08
    Node_1400BCC90* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    alignas(8) Key_1400BCC90 tKey;          // 0x20
};
struct Map_1400BCC90
{
    Node_1400BCC90* pRoot;                  // 0x00
    Node_1400BCC90* pLeftmost;              // 0x08
};
struct Position_1400BCC90
{
    Node_1400BCC90* pNode;                  // 0x00
    Node_1400BCC90** ppLink;                // 0x08
};

// 0x00000001400BCC90
Position_1400BCC90* sub_00000001400BCC90(Map_1400BCC90* pMap, Position_1400BCC90* pResult, const Key_1400BCC90* pKey)
{
    Node_1400BCC90* pParent = (Node_1400BCC90*)pMap;
    Node_1400BCC90* pNode = pMap->pRoot;
    if (pNode)
    {
        bool bLess;
        do
        {
            pParent = pNode;
            bLess = Less_1400BCC90(*pKey, pNode->tKey);
            pNode = bLess ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (!bLess)
        {
            pResult->pNode = pParent;
            pResult->ppLink = Less_1400BCC90(pParent->tKey, *pKey) ? &pParent->pRight : nullptr;
            return pResult;
        }
    }
    if (pParent != pMap->pLeftmost)
    {
        Node_1400BCC90* pPrevious = (Node_1400BCC90*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (!Less_1400BCC90(pPrevious->tKey, *pKey))
        {
            pResult->pNode = pPrevious;
            pResult->ppLink = nullptr;
            return pResult;
        }
    }
    pResult->pNode = pParent;
    pResult->ppLink = &pParent->pLeft;
    return pResult;
}
