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
    if (not pNode->bIsNil and pNode->pParent->pParent == pNode)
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

// A text of two-byte characters and its length.
struct View_14147EB00
{
    const wchar_t* pText;                   // 0x00
    unsigned long long nLength;             // 0x08
};
inline int CompareText(const wchar_t* a, const wchar_t* b, unsigned long long n) { for (; 0 < n; --n, ++a, ++b) if (*a != *b) return *a < *b ? -1 : 1; return 0; }
inline int Compare(const View_14147EB00& a, const View_14147EB00& b)
{
    const unsigned long long n = b.nLength < a.nLength ? b.nLength : a.nLength;
    if (n > 0) { const int nResult = CompareText(a.pText, b.pText, n); if ((unsigned int)nResult > 0) return nResult; } return (int)(a.nLength - b.nLength);
}
inline bool Less(const View_14147EB00& a, const View_14147EB00& b) { return Compare(a, b) < 0; }
struct Node
{
    Node* pParent;                          // 0x00
    Node* pLeft;                            // 0x08
    Node* pRight;                           // 0x10
    bool bBlack;                            // 0x18
    View_14147EB00 tKey;                    // 0x20
};
struct Place_14147EB00
{
    Node* pNode;                            // 0x00
    Node** ppLink;                          // 0x08
    
};
struct Map_14147EB00
{
    Node* pRoot;                            // 0x00
    Node* pLeftmost;                        // 0x08
    Node* pRightmost;                       // 0x10

    Place_14147EB00 sub_000000014147EB00(const View_14147EB00& tKey);
};
// 0x000000014147EB00
Place_14147EB00 Map_14147EB00::sub_000000014147EB00(const View_14147EB00& tKey)
{
    Node* pParent = (Node*)this;
    Node* pAt = pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->tKey);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    if (bLess)
    {
        if (pParent == pLeftmost)
            return {pParent, &pParent->pLeft};
        Node* const pBefore = (Node*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->tKey, tKey))
            return {pParent, &pParent->pLeft};
        return {pBefore, nullptr};
    }
    if (Less(pParent->tKey, tKey))
        return {pParent, &pParent->pRight};
    return {pParent, nullptr};
}
