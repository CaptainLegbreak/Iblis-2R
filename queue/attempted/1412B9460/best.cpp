// iblis: std:c++17
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0
struct View_1412B9460
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    const char* begin() const { return pData; }
    const char* end() const { return pData + nSize; }
};
struct Node_1412B9460
{
    Node_1412B9460* pParent;                // 0x00
    Node_1412B9460* pLeft;                  // 0x08
    Node_1412B9460* pRight;                 // 0x10
    char bIsNil;                            // 0x18
    View_1412B9460 tKey;                    // 0x20
};
struct Place_1412B9460
{
    Node_1412B9460* pNode;                  // 0x00
    Node_1412B9460** ppLink;                // 0x08  null: the key is there already
};
inline unsigned int Lower_1412B9460(unsigned char c)
{
    return c >= 'A' && c <= 'Z' ? c + 0x20 : c;
}
inline bool IsLess_1412B9460(char a, char b) { return Lower_1412B9460(a) < Lower_1412B9460(b); }
// Whether one name comes before another, capital or not.
__forceinline bool Less_1412B9460(const View_1412B9460& tA, const View_1412B9460& tB)
{
    const char* pA = tA.begin();
    const char* const pEndA = tA.end();
    const char* pB = tB.begin();
    const char* const pEndB = tB.end();
    for (; pA != pEndA && pB != pEndB; ++pA, ++pB)
    {
        if (IsLess_1412B9460(*pA, *pB))
            return true;
        if (IsLess_1412B9460(*pB, *pA))
            return false;
    }
    return pA == pEndA && pB != pEndB;
}
inline bool IsLessB_1412B9460(char a, char b) { return Lower_1412B9460(a) < Lower_1412B9460(b); }
__forceinline bool LessB_1412B9460(const View_1412B9460& tB, const View_1412B9460& tA)
{
    const char* pA = tA.begin();
    const char* const pEndA = tA.end();
    const char* pB = tB.begin();
    const char* const pEndB = tB.end();
    for (; pA != pEndA && pB != pEndB; ++pA, ++pB)
    {
        if (IsLessB_1412B9460(*pA, *pB))
            return true;
        if (IsLessB_1412B9460(*pB, *pA))
            return false;
    }
    return pA == pEndA && pB != pEndB;
}
struct Tree_1412B9460
{
    Node_1412B9460* pRoot;                  // 0x00
    Node_1412B9460* pFirst;                 // 0x08
    Node_1412B9460* pLast;                  // 0x10

    Place_1412B9460 FindPlace(const View_1412B9460& tKey);
};

// Finds where a name goes in the tree, or the node that has it.
// 0x00000001412B9460
Place_1412B9460 Tree_1412B9460::FindPlace(const View_1412B9460& tKey)
{
    Node_1412B9460* p = pRoot;
    Node_1412B9460* pParent = reinterpret_cast<Node_1412B9460*>(this);
    bool bLess = true;
    while (p)
    {
        pParent = p;
        bLess = Less_1412B9460(tKey, p->tKey);
        p = bLess ? p->pLeft : p->pRight;
    }
    if (bLess)
    {
        if (pParent == pFirst)
            return {pParent, &pParent->pLeft};
        Node_1412B9460* pBefore = reinterpret_cast<Node_1412B9460*>(sub_00000001400A00B0(reinterpret_cast<TreeNode_1400A00B0*>(pParent)));
        if (Less_1412B9460(pBefore->tKey, tKey))
            return {pParent, &pParent->pLeft};
        return {pBefore, nullptr};
    }
    if (LessB_1412B9460(tKey, pParent->tKey))
        return {pParent, &pParent->pRight};
    return {pParent, nullptr};
}
