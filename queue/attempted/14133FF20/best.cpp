// iblis: std:c++17
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0
struct View_14133FF20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    const char* begin() const { return pData; }
    const char* end() const { return pData + nSize; }
};
struct Node_14133FF20
{
    Node_14133FF20* pParent;                // 0x00
    Node_14133FF20* pLeft;                  // 0x08
    Node_14133FF20* pRight;                 // 0x10
    char bIsNil;                            // 0x18
    View_14133FF20 tKey;                    // 0x20
};
struct Place_14133FF20
{
    Node_14133FF20* pNode;                  // 0x00
    Node_14133FF20** ppLink;                // 0x08  null: the key is there already
};
inline unsigned int Lower_14133FF20(unsigned char c)
{
    return c >= 'A' && c <= 'Z' ? c + 0x20 : c;
}
inline bool IsLess_14133FF20(char a, char b) { return Lower_14133FF20(a) < Lower_14133FF20(b); }
// Whether one name comes before another, capital or not.
__forceinline bool Less_14133FF20(const View_14133FF20& tA, const View_14133FF20& tB)
{
    const char* pA = tA.begin();
    const char* const pEndA = tA.end();
    const char* pB = tB.begin();
    const char* const pEndB = tB.end();
    for (; pA != pEndA && pB != pEndB; ++pA, ++pB)
    {
        if (IsLess_14133FF20(*pA, *pB))
            return true;
        if (IsLess_14133FF20(*pB, *pA))
            return false;
    }
    return pA == pEndA && pB != pEndB;
}
inline bool IsLessB_14133FF20(char a, char b) { return Lower_14133FF20(a) < Lower_14133FF20(b); }
__forceinline bool LessB_14133FF20(const View_14133FF20& tB, const View_14133FF20& tA)
{
    const char* pA = tA.begin();
    const char* const pEndA = tA.end();
    const char* pB = tB.begin();
    const char* const pEndB = tB.end();
    for (; pA != pEndA && pB != pEndB; ++pA, ++pB)
    {
        if (IsLessB_14133FF20(*pA, *pB))
            return true;
        if (IsLessB_14133FF20(*pB, *pA))
            return false;
    }
    return pA == pEndA && pB != pEndB;
}
struct Tree_14133FF20
{
    Node_14133FF20* pRoot;                  // 0x00
    Node_14133FF20* pFirst;                 // 0x08
    Node_14133FF20* pLast;                  // 0x10

    Place_14133FF20 FindPlace(const View_14133FF20& tKey);
};

// Finds where a name goes in the tree, or the node that has it.
// 0x000000014133FF20
Place_14133FF20 Tree_14133FF20::FindPlace(const View_14133FF20& tKey)
{
    Node_14133FF20* p = pRoot;
    Node_14133FF20* pParent = reinterpret_cast<Node_14133FF20*>(this);
    bool bLess = true;
    while (p)
    {
        pParent = p;
        bLess = Less_14133FF20(tKey, p->tKey);
        p = bLess ? p->pLeft : p->pRight;
    }
    if (bLess)
    {
        if (pParent == pFirst)
            return {pParent, &pParent->pLeft};
        Node_14133FF20* pBefore = reinterpret_cast<Node_14133FF20*>(sub_00000001400B0EC0(reinterpret_cast<TreeNode_1400B0EC0*>(pParent)));
        if (Less_14133FF20(pBefore->tKey, tKey))
            return {pParent, &pParent->pLeft};
        return {pBefore, nullptr};
    }
    if (LessB_14133FF20(tKey, pParent->tKey))
        return {pParent, &pParent->pRight};
    return {pParent, nullptr};
}
