#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;              // 0x00
    RBNode_140820CD0* pLeft;                // 0x08
    RBNode_140820CD0* pRight;               // 0x10
    char nColor;                            // 0x18 (0 red, 1 black)
};

struct Tree_140BC4C30
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
};

RBNode_140820CD0* sub_0000000140BC4C30(Tree_140BC4C30* pTree, RBNode_140820CD0* pNode);   // 0x0000000140BC4C30

struct Object_140823C20
{
    char pad00[0x18];
    RBNode_140820CD0 tNode;                 // 0x18: the object's place in a tree
    void* pBuffer;                          // 0x38
};

// Whether the climb ends at a node: nothing is above it, or the node above points back at it.
inline bool IsTop(const RBNode_140820CD0* pNode)
{
    return !pNode->pParent || pNode->pParent->pParent == pNode;
}

// The tree a linked node belongs to, found by climbing from the node's parent.
inline Tree_140BC4C30* GetTree(RBNode_140820CD0* pNode)
{
    while (!IsTop(pNode))
        pNode = pNode->pParent;
    return reinterpret_cast<Tree_140BC4C30*>(pNode);
}

// Frees the object's buffer, unlinks the object from its tree if it is in one, then frees the object itself.
// 0x0000000140823C20
Object_140823C20* sub_0000000140823C20(Object_140823C20* pObject)
{
    sub_0000000140BB4BD0()->Free(pObject->pBuffer);
    if (pObject->tNode.pParent)
        sub_0000000140BC4C30(GetTree(pObject->tNode.pParent), &pObject->tNode);
    GetAllocator()->Free(pObject);
    return pObject;
}
