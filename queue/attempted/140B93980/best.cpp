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

Node_140B93870* sub_0000000140B93870(Key_140B93870 tKey, Node_140B93870* pTree);   // 0x0000000140B93870

extern const Key_140B93870 g_00000001416A8248;   // 0x00000001416A8248

// Inserts the node under the key into the splay tree and returns the new root; a node with an equal key joins that
// key's ring (with the placeholder key) and the root stays.
// 0x0000000140B93980
Node_140B93870* sub_0000000140B93980(const Key_140B93870* pKey, Node_140B93870* pRoot, Node_140B93870* pNode)
{
    if (!pNode)
        return pRoot;
    if (!pRoot)
    {
        pNode->pRight = nullptr;
        pNode->pLeft = nullptr;
    }
    else
    {
        pRoot = sub_0000000140B93870(*pKey, pRoot);
        if (Compare_140B93870(*pKey, pRoot->tKey) == 0)
        {
            pNode->pPrev = pRoot;
            pNode->tKey = g_00000001416A8248;
            pNode->pNext = pRoot->pNext;
            pRoot->pNext->pPrev = pNode;
            pRoot->pNext = pNode;
            return pRoot;
        }
        if (Compare_140B93870(*pKey, pRoot->tKey) < 0)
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
    pNode->pPrev = pNode;
    pNode->pNext = pNode;
    pNode->tKey = *pKey;
    return pNode;
}
