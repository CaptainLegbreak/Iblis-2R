// Finds where a key would go in the registry's string-keyed tree: the parent node and the child slot to link a
// new node into, or the node already holding the key with no slot.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct Key_140CC5FF0
{
    const char* pData;
    unsigned long long nSize;
};

inline int Compare_140CC5FF0(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nLength = nRight >= nLeft ? nLeft : nRight;
    if (nLength)
    {
        int nResult = memcmp(pLeft, pRight, nLength);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

inline int Compare_140CC5FF0(const Key_140CC5FF0& a, const Key_140CC5FF0& b)
{
    return Compare_140CC5FF0(a.pData, a.nSize, b.pData, b.nSize);
}

struct View_140CC5FF0
{
    const char* pData;
    unsigned long long nSize;

    View_140CC5FF0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    View_140CC5FF0(const Key_140CC5FF0& k) : pData(k.pData), nSize(k.nSize) {}
    int compare(const View_140CC5FF0& o) const
    {
        return Compare_140CC5FF0(pData, nSize, o.pData, o.nSize);
    }
};

struct Node_140CC30C0
{
    Node_140CC30C0* pRoot;                  // 0x00 (the anchor's root; a node's parent)
    Node_140CC30C0* pLeft;                  // 0x08
    Node_140CC30C0* pRight;                 // 0x10
    char pad18[0x08];
    Key_140CC5FF0 tKey;                     // 0x20
    char pad30[0x20];
    unsigned char nLevel;                   // 0x50
};

struct InsertPos_140CC5FF0
{
    Node_140CC30C0* pNode;
    Node_140CC30C0** ppSlot;
};

extern Node_140CC30C0 g_0000000141C349D8;   // 0x0000000141C349D8

struct Registry_140CC5FF0
{
    InsertPos_140CC5FF0 FindInsertPos(const Key_140CC5FF0& tKey);
};

// 0x0000000140CC5FF0
InsertPos_140CC5FF0 Registry_140CC5FF0::FindInsertPos(const Key_140CC5FF0& tKey)
{
    Node_140CC30C0* pParent = &g_0000000141C349D8;
    Node_140CC30C0* pNode = g_0000000141C349D8.pRoot;
    Node_140CC30C0* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    {
        const char* pKeyData = tKey.pData;
        unsigned long long nKeySize = tKey.nSize;
        do
        {
            pParent = pNode;
            const Key_140CC5FF0& tNodeKey = pNode->tKey;
            bLess = View_140CC5FF0(pKeyData, nKeySize).compare(View_140CC5FF0(tNodeKey)) < 0;
            pNode = bLess ? pNode->pLeft : pNode->pRight;
        } while (pNode);
    }
    if (bLess)
    {
    Less:
        if (pParent == g_0000000141C349D8.pLeft)
            return { pParent, &pParent->pLeft };
        pPrev = (Node_140CC30C0*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Compare_140CC5FF0(pPrev->tKey, tKey) < 0)
            return { pParent, &pParent->pLeft };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Compare_140CC5FF0(pPrev->tKey, tKey) < 0)
        return { pParent, &pParent->pRight };
    return { pPrev, nullptr };
}
