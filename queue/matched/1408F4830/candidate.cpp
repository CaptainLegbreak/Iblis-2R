// Finds where a key would go in the string-keyed tree anchored at 0x141D0CC00: the parent node and the child slot
// to link a new node into, or the node already holding the key with no slot.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
typedef unsigned long long U64;

struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct Key { const char* data; U64 size; };
// the anchor's first word is the root; a node's is its parent
struct Node_1408E82C0 { void* unused; Node_1408E82C0* right, * left; U64 flags; Key key; };
extern Node_1408E82C0* g_0000000141D0CC00; // 0x0000000141D0CC00

inline int Compare(const char* ad, U64 as, const char* bd, U64 bs)
{
    U64 size = bs >= as ? as : bs;
    if (size)
    {
        int result = memcmp(ad, bd, size);
        if (result)
            return result;
    }
    return (int)as - (int)bs;
}

inline int Compare(const Key& a, const Key& b)
{
    return Compare(a.data, a.size, b.data, b.size);
}

struct InsertPos_1408F4830
{
    Node_1408E82C0* pNode;
    Node_1408E82C0** ppSlot;
};

struct Registry_1408F4830
{
    InsertPos_1408F4830 FindInsertPos(const Key& tKey);
};

// 0x00000001408F4830
InsertPos_1408F4830 Registry_1408F4830::FindInsertPos(const Key& tKey)
{
    Node_1408E82C0* pSentinel = reinterpret_cast<Node_1408E82C0*>(&g_0000000141D0CC00);
    Node_1408E82C0* pParent = pSentinel;
    Node_1408E82C0* pNode = g_0000000141D0CC00;
    Node_1408E82C0* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    {
        U64 nKeySize = tKey.size;
        const char* pKeyData = tKey.data;
        do
        {
            pParent = pNode;
            const Key& tNodeKey = pNode->key;
            bLess = Compare(pKeyData, nKeySize, tNodeKey.data, tNodeKey.size) < 0;
            pNode = bLess ? pNode->right : pNode->left;
        } while (pNode);
    }
    if (bLess)
    {
    Less:
        if (pParent == pSentinel->right)
            return { pParent, &pParent->right };
        pPrev = (Node_1408E82C0*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (Compare(pPrev->key, tKey) < 0)
            return { pParent, &pParent->right };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Compare(pPrev->key, tKey) < 0)
        return { pParent, &pParent->left };
    return { pPrev, nullptr };
}
