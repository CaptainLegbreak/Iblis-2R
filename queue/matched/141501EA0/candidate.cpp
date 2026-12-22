// Finds where a key would go in a unique-key tree: the parent node and the child slot to link a new node into, or
// the node already holding the key with no slot.
struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct Key_141501EA0;
struct Less_141501EA0 {};
bool sub_0000000141501DD0(const Less_141501EA0* pLess, const Key_141501EA0* pA, const Key_141501EA0* pB);   // 0x0000000141501DD0

struct Node_141501EA0
{
    Node_141501EA0* pParent;                // 0x00
    Node_141501EA0* pLeft;                  // 0x08
    Node_141501EA0* pRight;                 // 0x10
    char bColor;                            // 0x18
    char bIsNil;                            // 0x19
    unsigned char aKey[6];                  // 0x1A
    // key at 0x20
    const Key_141501EA0* GetKey() const { return (const Key_141501EA0*)((const char*)this + 0x20); }
};

struct InsertPos_141501EA0
{
    Node_141501EA0* pNode;
    Node_141501EA0** ppSlot;
};

struct Tree_141501EA0
{
    Node_141501EA0* pRoot;                  // 0x00
    Node_141501EA0* pLeftmost;              // 0x08

    InsertPos_141501EA0 FindInsertPos(const Key_141501EA0* pKey);
};

// 0x0000000141501EA0
InsertPos_141501EA0 Tree_141501EA0::FindInsertPos(const Key_141501EA0* pKey)
{
    const Less_141501EA0* pLess = (const Less_141501EA0*)this;
    Node_141501EA0* pParent = (Node_141501EA0*)this;
    Node_141501EA0* pNode = pRoot;
    bool bLess = true;
    while (pNode)
    {
        pParent = pNode;
        bLess = sub_0000000141501DD0(pLess, pKey, pNode->GetKey());
        pNode = bLess ? pNode->pLeft : pNode->pRight;
    }
    if (!bLess)
    {
        if (sub_0000000141501DD0(pLess, pParent->GetKey(), pKey))
            return { pParent, &pParent->pRight };
        return { pParent, nullptr };
    }
    if (pParent == pLeftmost)
        return { pParent, &pParent->pLeft };
    Node_141501EA0* pPrev = (Node_141501EA0*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
    if (sub_0000000141501DD0(pLess, pPrev->GetKey(), pKey))
        return { pParent, &pParent->pLeft };
    return { pPrev, nullptr };
}
