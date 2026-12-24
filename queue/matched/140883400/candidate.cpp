// Finds where a key would go in the string-keyed tree anchored at 0x141C1DA30: the parent node and the child slot
// to link a new node into, or the node already holding the key with no slot.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
typedef unsigned long long U64;

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct Key { const char* data; U64 size; };
// the anchor's first word is the root; a node's is its parent
struct Node_140876E90 { void* unused; Node_140876E90* right, * left; U64 flags; Key key; };
extern Node_140876E90* g_0000000141C1DA30; // 0x0000000141C1DA30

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

struct InsertPos_140883400
{
    Node_140876E90* pNode;
    Node_140876E90** ppSlot;
};

struct Registry_140883400
{
    InsertPos_140883400 FindInsertPos(const Key& tKey);
};

// 0x0000000140883400
InsertPos_140883400 Registry_140883400::FindInsertPos(const Key& tKey)
{
    Node_140876E90* pSentinel = reinterpret_cast<Node_140876E90*>(&g_0000000141C1DA30);
    Node_140876E90* pParent = pSentinel;
    Node_140876E90* pNode = g_0000000141C1DA30;
    Node_140876E90* pPrev;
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
        pPrev = (Node_140876E90*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Compare(pPrev->key, tKey) < 0)
            return { pParent, &pParent->right };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Compare(pPrev->key, tKey) < 0)
        return { pParent, &pParent->left };
    return { pPrev, nullptr };
}
