#include <string.h>
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorTable_140BC0B70
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};

struct Node_140BC0D30
{
    Node_140BC0D30* pParent;    // 0x00
    Node_140BC0D30* pLeft;      // 0x08
    Node_140BC0D30* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

struct Tree_140BC0D30
{
    void InsertFixup(Node_140BC0D30* pNode);   // 0x0000000140BC0D30
};

struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct Head_140BC0B70
{
    unsigned long long an00[0x11];      // 0x00
};

struct Value_140BC0B70
{
    Head_140BC0B70 tHead;
    unsigned char aBody[0x1E78];
    bool bEnabled; 
    unsigned char aRest[7];
    Value_140BC0B70() : tHead() { memset(aRest, 0, 7); memset(aBody, 0, sizeof(aBody)); bEnabled = true; } 
};

struct ValueNode_140BC0B70 : Node_140BC0D30
{
    unsigned int nKey;                  // 0x20
    Value_140BC0B70 tValue;             // 0x28
};

// The tree is a global: LTCG folded `this` to it.
extern ValueNode_140BC0B70* g_0000000141D1CA10;     // 0x0000000141D1CA10
extern ValueNode_140BC0B70* g_0000000141D1CA18;     // 0x0000000141D1CA18
extern ValueNode_140BC0B70* g_0000000141D1CA20;     // 0x0000000141D1CA20
extern unsigned long long g_0000000141D1CA30;       // 0x0000000141D1CA30

// Finds where a key belongs: its node and no link when it is there, otherwise the node and the link to hang it from.
inline ValueNode_140BC0B70* FindPosition_140BC0B70(const unsigned int* pKey, Node_140BC0D30**& ppSlot)
{
    ValueNode_140BC0B70* pParent = (ValueNode_140BC0B70*)&g_0000000141D1CA10;
    ValueNode_140BC0B70* pNode = g_0000000141D1CA10;
    if (pNode)
    {
        unsigned int nKey = *pKey;
        unsigned int nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = (ValueNode_140BC0B70*)(nKey < nNodeKey ? pNode->pLeft : pNode->pRight);
        } while (pNode);
        if (nKey >= nNodeKey)
        {
            if (nKey <= nNodeKey)
            {
                ppSlot = nullptr;
                return pParent;
            }
            ppSlot = &pParent->pRight;
            return pParent;
        }
    }
    if (pParent != g_0000000141D1CA18)
    {
        ValueNode_140BC0B70* pPrevious = (ValueNode_140BC0B70*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pPrevious->nKey >= *pKey)
        {
            ppSlot = nullptr;
            return pPrevious;
        }
    }
    ppSlot = &pParent->pLeft;
    return pParent;
}

inline void Link_140BC0B70(ValueNode_140BC0B70* pNew, ValueNode_140BC0B70* pParent, Node_140BC0D30** ppSlot)
{
    ++g_0000000141D1CA30;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->nColor = 0;
    if (pParent == (ValueNode_140BC0B70*)&g_0000000141D1CA10)
    {
        g_0000000141D1CA10 = pNew;
        g_0000000141D1CA18 = pNew;
        g_0000000141D1CA20 = pNew;
    }
    else
    {
        *ppSlot = pNew;
        if (pParent == g_0000000141D1CA18 && ppSlot == &pParent->pLeft)
            g_0000000141D1CA18 = pNew;
        if (pParent == g_0000000141D1CA20 && ppSlot == &pParent->pRight)
            g_0000000141D1CA20 = pNew;
    }
    ((Tree_140BC0D30*)&g_0000000141D1CA10)->InsertFixup(pNew);
}

// Finds the value for a key, adding a zeroed, enabled one when the key is new.
// 0x0000000140BC0B70
Value_140BC0B70* sub_0000000140BC0B70(Tree_140BC0D30*, const unsigned int* pKey)
{
    Node_140BC0D30** ppSlot;
    ValueNode_140BC0B70* pNode = FindPosition_140BC0B70(pKey, ppSlot);
    if (ppSlot)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = (*(AllocatorTable_140BC0B70**)pAllocator)->pfnAllocate;
        ValueNode_140BC0B70* pNew = (ValueNode_140BC0B70*)pfnAllocate(pAllocator, sizeof(ValueNode_140BC0B70), 0x10);
        pNew->nKey = *pKey;
        new (&pNew->tValue) Value_140BC0B70();
        Link_140BC0B70(pNew, pNode, ppSlot);
        pNode = pNew;
    }
    return &pNode->tValue;
}
