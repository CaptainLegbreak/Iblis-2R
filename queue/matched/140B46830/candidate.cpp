// iblis: std:c++17
#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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

struct Node_140B469F0
{
    Node_140B469F0* pParent;                // 0x00
    Node_140B469F0* pLeft;                  // 0x08
    Node_140B469F0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18: 0 red, 1 black
};
struct Tree_140B469F0
{
    void InsertFixup(Node_140B469F0* pNode);   // 0x0000000140B469F0
};
struct Head_140B46830
{
    unsigned long long an00[0x11];          // 0x00
};
struct Value_140B46830
{
    Head_140B46830 tHead;                   // 0x0000
    unsigned char aBody[0x1E78];            // 0x0088
    bool bEnabled;                          // 0x1F00
    unsigned char aRest[7];                 // 0x1F01

    Value_140B46830() : tHead()
    {
        memset(aRest, 0, 7);
        memset(aBody, 0, sizeof(aBody));
        bEnabled = true;
    }
};
struct ValueNode_140B46830 : Node_140B469F0
{
    unsigned int nKey;                      // 0x20
    Value_140B46830 tValue;                 // 0x28
};
struct Map_140B46830
{
    ValueNode_140B46830* pRoot;                            // 0x00
    ValueNode_140B46830* pLeftmost;                        // 0x08
    ValueNode_140B46830* pRightmost;                       // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long nCount;              // 0x20
};
extern Map_140B46830 g_0000000141C2D538;    // 0x0000000141C2D538
// iblis: differs the whole map; the other units name only its first member, the root

// Finds the place of a key: the link to hang it from and the node that has the link, or no link and the node that has the key.
inline Node_140B469F0** FindLink(const unsigned int& nKey, ValueNode_140B46830*& pParentOut, ValueNode_140B46830*& pFound)
{
    ValueNode_140B46830* pParent = (ValueNode_140B46830*)&g_0000000141C2D538;
    ValueNode_140B46830* pAt = g_0000000141C2D538.pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = nKey < pAt->nKey;
        pAt = (ValueNode_140B46830*)(bLess ? pAt->pLeft : pAt->pRight);
    }
    pParentOut = pParent;
    if (bLess)
    {
        if (pParent == g_0000000141C2D538.pLeftmost)
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        ValueNode_140B46830* const pBefore = (ValueNode_140B46830*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (pBefore->nKey < nKey)
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        pFound = pBefore;
        return nullptr;
    }
    pFound = pParent;
    if (pParent->nKey < nKey)
        return &pParent->pRight;
    return nullptr;
}
__forceinline ValueNode_140B46830* InsertAt(Node_140B469F0** ppLink, ValueNode_140B46830* pParent, const unsigned int& nKey)
{
    ValueNode_140B46830* const pNew = (ValueNode_140B46830*)sub_0000000140B3AC60()->Allocate(sizeof(ValueNode_140B46830), 0x10);
    pNew->nKey = nKey;
    new (&pNew->tValue) Value_140B46830();
    ++g_0000000141C2D538.nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->nColor = 0;
    if (pParent == (ValueNode_140B46830*)&g_0000000141C2D538)
    {
        g_0000000141C2D538.pRoot = pNew;
        g_0000000141C2D538.pLeftmost = pNew;
        g_0000000141C2D538.pRightmost = pNew;
    }
    else
    {
        *ppLink = pNew;
        if (pParent == g_0000000141C2D538.pLeftmost && ppLink == &pParent->pLeft)
            g_0000000141C2D538.pLeftmost = pNew;
        if (pParent == g_0000000141C2D538.pRightmost && ppLink == &pParent->pRight)
            g_0000000141C2D538.pRightmost = pNew;
    }
    // The fix-up never reads its first argument; it names the one map itself.
    ((Tree_140B469F0*)nullptr)->InsertFixup(pNew);
    return pNew;
}
// The value of a key in the one global map; a new, empty one when the key is not there yet.
// 0x0000000140B46830
Value_140B46830* sub_0000000140B46830(Tree_140B469F0* pUnused, const unsigned int& nKey)
{
    ValueNode_140B46830* pParent;
    ValueNode_140B46830* pFound;
    Node_140B469F0** const ppLink = FindLink(nKey, pParent, pFound);
    if (ppLink)
        pFound = InsertAt(ppLink, pParent, nKey);
    return &pFound->tValue;
}
