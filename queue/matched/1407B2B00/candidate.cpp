#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;              // 0x00
    RBNode_1407AFBB0* pLeft;                // 0x08
    RBNode_1407AFBB0* pRight;               // 0x10
    char nColor;                            // 0x18 (0 red, 1 black)
};

struct Tree_140B4A8F0
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
};

RBNode_1407AFBB0* sub_0000000140B4A8F0(Tree_140B4A8F0* pTree, RBNode_1407AFBB0* pNode);   // 0x0000000140B4A8F0

struct Object_1407B2B00
{
    char pad00[0x18];
    RBNode_1407AFBB0 tNode;                 // 0x18: the object's place in a tree
    void* pBuffer;                          // 0x38
};

// Whether the climb ends at a node: nothing is above it, or the node above points back at it.
inline bool IsTop(const RBNode_1407AFBB0* pNode)
{
    return !pNode->pParent || pNode->pParent->pParent == pNode;
}

// The tree a linked node belongs to, found by climbing from the node's parent.
inline Tree_140B4A8F0* GetTree(RBNode_1407AFBB0* pNode)
{
    while (!IsTop(pNode))
        pNode = pNode->pParent;
    return reinterpret_cast<Tree_140B4A8F0*>(pNode);
}

// Frees the object's buffer, unlinks the object from its tree if it is in one, then frees the object itself.
// 0x00000001407B2B00
Object_1407B2B00* sub_00000001407B2B00(Object_1407B2B00* pObject)
{
    sub_0000000140B3AC60()->Free(pObject->pBuffer);
    if (pObject->tNode.pParent)
        sub_0000000140B4A8F0(GetTree(pObject->tNode.pParent), &pObject->tNode);
    GetAllocator()->Free(pObject);
    return pObject;
}
