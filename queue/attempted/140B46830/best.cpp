#include <string.h>
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorTable_140B46830
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};

struct Node_140B469F0
{
    Node_140B469F0* pParent;    // 0x00
    Node_140B469F0* pLeft;      // 0x08
    Node_140B469F0* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

struct Tree_140B469F0
{
    void InsertFixup(Node_140B469F0* pNode);   // 0x0000000140B469F0
};

struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct Head_140B46830
{
    unsigned long long an00[0x11];      // 0x00
};

struct Value_140B46830
{
    Head_140B46830 tHead;
    unsigned char aBody[0x1E78];
    bool bEnabled; 
    unsigned char aRest[7];
    Value_140B46830() : tHead() { memset(aRest, 0, 7); memset(aBody, 0, sizeof(aBody)); bEnabled = true; } 
};

struct ValueNode_140B46830 : Node_140B469F0
{
    unsigned int nKey;                  // 0x20
    Value_140B46830 tValue;             // 0x28
};

// The tree is a global: LTCG folded `this` to it.
extern ValueNode_140B46830* g_0000000141C2D538;     // 0x0000000141C2D538
extern ValueNode_140B46830* g_0000000141C2D540;     // 0x0000000141C2D540
extern ValueNode_140B46830* g_0000000141C2D548;     // 0x0000000141C2D548
extern unsigned long long g_0000000141C2D558;       // 0x0000000141C2D558

// Finds where a key belongs: its node and no link when it is there, otherwise the node and the link to hang it from.
inline ValueNode_140B46830* FindPosition_140B46830(const unsigned int* pKey, Node_140B469F0**& ppSlot)
{
    ValueNode_140B46830* pParent = (ValueNode_140B46830*)&g_0000000141C2D538;
    ValueNode_140B46830* pNode = g_0000000141C2D538;
    if (pNode)
    {
        unsigned int nKey = *pKey;
        unsigned int nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = (ValueNode_140B46830*)(nKey < nNodeKey ? pNode->pLeft : pNode->pRight);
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
    if (pParent != g_0000000141C2D540)
    {
        ValueNode_140B46830* pPrevious = (ValueNode_140B46830*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (pPrevious->nKey >= *pKey)
        {
            ppSlot = nullptr;
            return pPrevious;
        }
    }
    ppSlot = &pParent->pLeft;
    return pParent;
}

inline void Link_140B46830(ValueNode_140B46830* pNew, ValueNode_140B46830* pParent, Node_140B469F0** ppSlot)
{
    ++g_0000000141C2D558;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->nColor = 0;
    if (pParent == (ValueNode_140B46830*)&g_0000000141C2D538)
    {
        g_0000000141C2D538 = pNew;
        g_0000000141C2D540 = pNew;
        g_0000000141C2D548 = pNew;
    }
    else
    {
        *ppSlot = pNew;
        if (pParent == g_0000000141C2D540 && ppSlot == &pParent->pLeft)
            g_0000000141C2D540 = pNew;
        if (pParent == g_0000000141C2D548 && ppSlot == &pParent->pRight)
            g_0000000141C2D548 = pNew;
    }
    ((Tree_140B469F0*)&g_0000000141C2D538)->InsertFixup(pNew);
}

// Finds the value for a key, adding a zeroed, enabled one when the key is new.
// 0x0000000140B46830
Value_140B46830* sub_0000000140B46830(Tree_140B469F0*, const unsigned int* pKey)
{
    Node_140B469F0** ppSlot;
    ValueNode_140B46830* pNode = FindPosition_140B46830(pKey, ppSlot);
    if (ppSlot)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAllocate = (*(AllocatorTable_140B46830**)pAllocator)->pfnAllocate;
        ValueNode_140B46830* pNew = (ValueNode_140B46830*)pfnAllocate(pAllocator, sizeof(ValueNode_140B46830), 0x10);
        pNew->nKey = *pKey;
        new (&pNew->tValue) Value_140B46830();
        Link_140B46830(pNew, pNode, ppSlot);
        pNode = pNew;
    }
    return &pNode->tValue;
}
