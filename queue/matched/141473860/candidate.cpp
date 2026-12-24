// Finds where a key would go in a unique-key tree: the parent node and the child slot to link a new node into, or
// the node already holding the key with no slot.
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct Key_141473860;
struct Less_141473860 {};
bool sub_0000000141473790(const Less_141473860* pLess, const Key_141473860* pA, const Key_141473860* pB);   // 0x0000000141473790

struct Node_141473860
{
    Node_141473860* pParent;                // 0x00
    Node_141473860* pLeft;                  // 0x08
    Node_141473860* pRight;                 // 0x10
    char bColor;                            // 0x18
    char bIsNil;                            // 0x19
    unsigned char aKey[6];                  // 0x1A
    // key at 0x20
    const Key_141473860* GetKey() const { return (const Key_141473860*)((const char*)this + 0x20); }
};

struct InsertPos_141473860
{
    Node_141473860* pNode;
    Node_141473860** ppSlot;
};

struct Tree_141473860
{
    Node_141473860* pRoot;                  // 0x00
    Node_141473860* pLeftmost;              // 0x08

    InsertPos_141473860 FindInsertPos(const Key_141473860* pKey);
};

// 0x0000000141473860
InsertPos_141473860 Tree_141473860::FindInsertPos(const Key_141473860* pKey)
{
    const Less_141473860* pLess = (const Less_141473860*)this;
    Node_141473860* pParent = (Node_141473860*)this;
    Node_141473860* pNode = pRoot;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = sub_0000000141473790(pLess, pKey, pNode->GetKey());
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    if (!bLess)
    {
        if (sub_0000000141473790(pLess, pParent->GetKey(), pKey))
            return { pParent, &pParent->pRight };
        return { pParent, nullptr };
    }
    if (pParent == pLeftmost)
        return { pParent, &pParent->pLeft };
    Node_141473860* pPrev = (Node_141473860*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
    if (sub_0000000141473790(pLess, pPrev->GetKey(), pKey))
        return { pParent, &pParent->pLeft };
    return { pPrev, nullptr };
}
