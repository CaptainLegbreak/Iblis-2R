#include <intrin.h>
// Inserts a key into a red-black tree ordered by the keys' names; returns the node and whether it is new.
struct IAllocator_415AEB00
{
    virtual void* Alloc(unsigned long long nSize);
    virtual void* AllocAligned(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0
// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
struct RBNode_1400A60F0
{
    RBNode_1400A60F0* pParent;      // 0x00
    RBNode_1400A60F0* pLeft;        // 0x08
    RBNode_1400A60F0* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// 0x00000001400A60F0
__declspec(noinline) static void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400A60F0* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400A60F0* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400A60F0(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400A60F0* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400A60F0(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}

struct Key_1412B3F50
{
    char unk0x00[0x28];
    const char* szName;                     // 0x28
};
struct Node_1412B3F50 : RBNode_1400A60F0
{
    Key_1412B3F50* pKey;                    // 0x20
};
struct Result_1412B3F50
{
    Node_1412B3F50* pNode;                  // 0x00
    bool bInserted;                         // 0x08
};
extern "C" int strcmp(const char*, const char*);
#pragma intrinsic(strcmp)
struct Tree_1412B3F50
{
    Node_1412B3F50* pRoot;                  // 0x00: the header is the end node: its parent is the root
    Node_1412B3F50* pFirst;                 // 0x08
    Node_1412B3F50* pLast;                  // 0x10
    bool bBlack;                            // 0x18
    unsigned long long nCount;              // 0x20

    Node_1412B3F50* End() { return (Node_1412B3F50*)this; }
    static __forceinline bool Less(const Key_1412B3F50* pA, const Key_1412B3F50* pB) { return strcmp(pA->szName, pB->szName) < 0; }
    Result_1412B3F50 Insert(Key_1412B3F50* const& pKey);
    __forceinline Node_1412B3F50* InsertAt(Node_1412B3F50** ppLink, Node_1412B3F50* pParent, Key_1412B3F50* const& pKey)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        typedef void* (*AllocAligned_t)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
        const AllocAligned_t pfnAlloc = (*(AllocAligned_t**)pAllocator)[1];
        Node_1412B3F50* pNode = (Node_1412B3F50*)pfnAlloc(pAllocator, sizeof(Node_1412B3F50), 0x10);
        pNode->pKey = pKey;
        ++nCount;
        pNode->pParent = pParent;
        pNode->pLeft = nullptr;
        pNode->pRight = nullptr;
        pNode->bBlack = false;
        if (pParent == End())
        {
            pRoot = pNode;
            pFirst = pNode;
            pLast = pNode;
        }
        else
        {
            *ppLink = pNode;
            if (pParent == pFirst && ppLink == (Node_1412B3F50**)&pParent->pLeft)
                pFirst = pNode;
            if (pParent == pLast && ppLink == (Node_1412B3F50**)&pParent->pRight)
                pLast = pNode;
        }
        sub_00000001400A60F0((RBNode_1400A60F0**)this, pNode);
        return pNode;
    }
};

// 0x00000001412B3F50
Result_1412B3F50 Tree_1412B3F50::Insert(Key_1412B3F50* const& pKey)
{
    Result_1412B3F50 tResult;
    Node_1412B3F50* pParent = End();
    Node_1412B3F50* pAt = pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(pKey, pAt->pKey);
        pAt = (Node_1412B3F50*)(bLess ? pAt->pLeft : pAt->pRight);
    }
    Node_1412B3F50* pFound;
    Node_1412B3F50** ppLink;
    if (bLess)
    {
        if (pParent != pFirst)
        {
            pFound = (Node_1412B3F50*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
            if (!Less(pFound->pKey, pKey))
                goto Found;
        }
        ppLink = (Node_1412B3F50**)&pParent->pLeft;
        pFound = pParent;
    }
    else
    {
        const bool bGreater = Less(pParent->pKey, pKey);
        _ReadWriteBarrier();
        pFound = pParent;
        if (!bGreater)
            goto Found;
        ppLink = (Node_1412B3F50**)&pParent->pRight;
    }
    if (ppLink)
    {
        tResult.pNode = InsertAt(ppLink, pParent, pKey);
        tResult.bInserted = true;
        return tResult;
    }
Found:
    tResult.pNode = pFound;
    tResult.bInserted = false;
    return tResult;
}
