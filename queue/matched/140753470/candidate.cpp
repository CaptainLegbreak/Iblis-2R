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

struct Key_140753470
{
    const char* pData;
    unsigned long long nSize;
};

inline int Compare_140753470(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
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

inline int Compare_140753470(const Key_140753470& a, const Key_140753470& b)
{
    unsigned long long nRight = b.nSize;
    unsigned long long nLeft = a.nSize;
    unsigned long long nLength = nRight >= nLeft ? nLeft : nRight;
    if (nLength)
    {
        int nResult = memcmp(a.pData, b.pData, nLength);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

inline int Compare_140753470(const char* pLeft, unsigned long long nLeft, const Key_140753470& b)
{
    unsigned long long nRight = b.nSize;
    unsigned long long nLength = nRight >= nLeft ? nLeft : nRight;
    if (nLength)
    {
        int nResult = memcmp(pLeft, b.pData, nLength);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

struct Node_140CC30C0
{
    Node_140CC30C0* pRoot;                  // 0x00 (the anchor's root; a node's parent)
    Node_140CC30C0* pLeft;                  // 0x08
    Node_140CC30C0* pRight;                 // 0x10
    char pad18[0x08];
    Key_140753470 tKey;                     // 0x20
    char pad30[0x20];
    unsigned char nLevel;                   // 0x50
};

struct InsertPos_140753470
{
    Node_140CC30C0* pNode;
    Node_140CC30C0** ppSlot;
};

struct Registry_140753470
{
    Node_140CC30C0 tAnchor;                 // 0x00

    InsertPos_140753470 FindInsertPos(const Key_140753470& tKey);
};

// 0x0000000140753470
InsertPos_140753470 Registry_140753470::FindInsertPos(const Key_140753470& tKey)
{
    Node_140CC30C0* pParent = &tAnchor;
    Node_140CC30C0* pNode = tAnchor.pRoot;
    Node_140CC30C0* pPrev;
    bool bLess;
    if (!pNode)
        goto Less;
    {
        unsigned long long nKeySize = tKey.nSize;
        const char* pKeyData = tKey.pData;
        do
        {
            pParent = pNode;
            bLess = Compare_140753470(pKeyData, nKeySize, pNode->tKey) < 0;
            pNode = bLess ? pNode->pLeft : pNode->pRight;
        } while (pNode);
    }
    if (bLess)
    {
    Less:
        if (pParent == tAnchor.pLeft)
            return { pParent, &pParent->pLeft };
        pPrev = (Node_140CC30C0*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Compare_140753470(pPrev->tKey, tKey) < 0)
            return { pParent, &pParent->pLeft };
        return { pPrev, nullptr };
    }
    pPrev = pParent;
    if (Compare_140753470(pPrev->tKey, tKey) < 0)
        return { pParent, &pParent->pRight };
    return { pPrev, nullptr };
}
