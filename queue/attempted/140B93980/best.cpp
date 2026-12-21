// Top-down splay of a binary search tree on a (64-bit, 32-bit) key: brings the node with the key, or the last node
// on its search path, to the root and returns it.
struct Key_140B93870
{
    long long nHigh;                        // 0x00
    int nLow;                               // 0x08
};

inline int Compare_140B93870(const Key_140B93870& tA, const Key_140B93870& tB)
{
    if (tA.nHigh < tB.nHigh)
        return -1;
    if (tA.nHigh > tB.nHigh)
        return 1;
    if (tA.nLow < tB.nLow)
        return -1;
    if (tA.nLow > tB.nLow)
        return 1;
    return 0;
}

struct Node_140B93870
{
    Node_140B93870* pLeft;                  // 0x00
    Node_140B93870* pRight;                 // 0x08
    Node_140B93870* pPrev;                  // 0x10 (ring of nodes with the same key)
    Node_140B93870* pNext;                  // 0x18
    Key_140B93870 tKey;                     // 0x20
    void* p30;                              // 0x30
};

namespace
{
// The verified splay, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140B93870
__declspec(noinline) Node_140B93870* sub_0000000140B93870(Key_140B93870 tKey, Node_140B93870* pTree)
{
    Node_140B93870 tHeader;
    Node_140B93870* pLeftTail;
    Node_140B93870* pRightTail;
    Node_140B93870* pChild;

    if (!pTree)
        return pTree;
    tHeader.pLeft = tHeader.pRight = nullptr;
    pLeftTail = pRightTail = &tHeader;
    for (;;)
    {
        if (Compare_140B93870(tKey, pTree->tKey) < 0)
        {
            if (!pTree->pLeft)
                break;
            if (Compare_140B93870(tKey, pTree->pLeft->tKey) < 0)
            {
                pChild = pTree->pLeft;
                pTree->pLeft = pChild->pRight;
                pChild->pRight = pTree;
                pTree = pChild;
                if (!pTree->pLeft)
                    break;
            }
            pRightTail->pLeft = pTree;
            pRightTail = pTree;
            pTree = pTree->pLeft;
        }
        else if (Compare_140B93870(tKey, pTree->tKey) > 0)
        {
            if (!pTree->pRight)
                break;
            if (Compare_140B93870(tKey, pTree->pRight->tKey) > 0)
            {
                pChild = pTree->pRight;
                pTree->pRight = pChild->pLeft;
                pChild->pLeft = pTree;
                pTree = pChild;
                if (!pTree->pRight)
                    break;
            }
            pLeftTail->pRight = pTree;
            pLeftTail = pTree;
            pTree = pTree->pRight;
        }
        else
            break;
    }
    pLeftTail->pRight = pTree->pLeft;
    pRightTail->pLeft = pTree->pRight;
    pTree->pLeft = tHeader.pRight;
    pTree->pRight = tHeader.pLeft;
    return pTree;
}
}

inline int CompareKey_140B93980(const Key_140B93870& tA, const Key_140B93870& tB)
{
    if (tA.nHigh < tB.nHigh)
        return -1;
    if (tA.nHigh > tB.nHigh)
        return 1;
    return tA.nLow < tB.nLow ? -1 : tA.nLow > tB.nLow ? 1 : 0;
}

extern const Key_140B93870 g_00000001416A8248;   // 0x00000001416A8248

// Inserts the node under the key into the splay tree and returns the new root; a node with an equal key joins that
// key's ring (with the placeholder key) and the root stays.
// 0x0000000140B93980
Node_140B93870* sub_0000000140B93980(const Key_140B93870* pKey, Node_140B93870* pRoot, Node_140B93870* pNode)
{
    if (!pNode)
        return pRoot;
    if (pRoot)
    {
        pRoot = sub_0000000140B93870(*pKey, pRoot);
        if (CompareKey_140B93980(*pKey, pRoot->tKey) == 0)
        {
            Key_140B93870 tPlaceholder = g_00000001416A8248;
            pNode->pPrev = pRoot;
            pNode->tKey = tPlaceholder;
            pNode->pNext = pRoot->pNext;
            pRoot->pNext->pPrev = pNode;
            pRoot->pNext = pNode;
            return pRoot;
        }
        if (CompareKey_140B93980(*pKey, pRoot->tKey) < 0)
        {
            pNode->pLeft = pRoot->pLeft;
            pNode->pRight = pRoot;
            pRoot->pLeft = nullptr;
        }
        else
        {
            pNode->pRight = pRoot->pRight;
            pNode->pLeft = pRoot;
            pRoot->pRight = nullptr;
        }
    }
    else
    {
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
    }
    Key_140B93870 tKey = *pKey;
    pNode->pPrev = pNode;
    pNode->pNext = pNode;
    pNode->tKey = tKey;
    return pNode;
}
