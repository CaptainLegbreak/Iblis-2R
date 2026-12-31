#include <iso646.h>
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};

// Steps a tree iterator back to the previous node.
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


struct Key_1409ED6E0
{
    char szText[0x80];
};
// Compares two texts as C does.
inline int Compare(const char* szA, const char* szB)
{
    int nB; const char* pB; const char* pA; int nA;
    pB = szB; pA = szA; nB = (unsigned char)*pB; ++pB; nA = (unsigned char)*pA; ++pA;
    while (nA and nA == nB) { nA = (unsigned char)*pA++; nB = (unsigned char)*pB++; }
    return nA - nB;
}
inline int Compare(const Key_1409ED6E0& a, const Key_1409ED6E0& b) { return Compare(a.szText, b.szText); }
inline bool Less(const Key_1409ED6E0& a, const Key_1409ED6E0& b) { return Compare(a.szText, b.szText) < 0; }
struct KeyNode
{
    KeyNode* pParent;                       // 0x00
    KeyNode* pLeft;                         // 0x08
    KeyNode* pRight;                        // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    Key_1409ED6E0 tKey;                     // 0x20
};
struct Place_1409ED6E0
{
    KeyNode* pNode;                         // 0x00: the node to hang a new one on, or the one that has the key
    KeyNode** ppLink;                       // 0x08: null when the key is there
    
};
struct KeyMap
{
    KeyNode* pRoot;                         // 0x00
    KeyNode* pLeftmost;                     // 0x08
    KeyNode* pRightmost;                    // 0x10

    Place_1409ED6E0 sub_00000001409ED6E0(const Key_1409ED6E0& tKey);
};
// 0x00000001409ED6E0
Place_1409ED6E0 KeyMap::sub_00000001409ED6E0(const Key_1409ED6E0& tKey)
{
    KeyNode* pParent = (KeyNode*)this;
    KeyNode* pAt = pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt; bLess = Less(tKey, pAt->tKey);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    if (bLess)
    {
        if (pParent == pLeftmost)
            return {pParent, &pParent->pLeft};
        KeyNode* const pBefore = (KeyNode*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->tKey, tKey))
            return {pParent, &pParent->pLeft};
        return {pBefore, nullptr};
    }
    if (Less(pParent->tKey, tKey))
        return {pParent, &pParent->pRight};
    return {pParent, nullptr};
}
