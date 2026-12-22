#include <intrin.h>
// Inserts a key into a red-black tree ordered by the keys' names; returns the node and whether it is new.
struct IAllocator_415AEB00
{
    virtual void* Alloc(unsigned long long nSize);
    virtual void* AllocAligned(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0
// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
struct RBNode_1400BD060
{
    RBNode_1400BD060* pParent;      // 0x00
    RBNode_1400BD060* pLeft;        // 0x08
    RBNode_1400BD060* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pRight;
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

static inline void RotateRight_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pLeft;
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

// 0x00000001400BD060
__declspec(noinline) static void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400BD060* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400BD060* pUncle = pGrand->pRight;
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
                    RotateLeft_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400BD060(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400BD060* pUncle = pGrand->pLeft;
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
                    RotateRight_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400BD060(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}

struct Key_14133AA00
{
    char unk0x00[0x28];
    const char* szName;                     // 0x28
};
struct Node_14133AA00 : RBNode_1400BD060
{
    Key_14133AA00* pKey;                    // 0x20
};
struct Result_14133AA00
{
    Node_14133AA00* pNode;                  // 0x00
    bool bInserted;                         // 0x08
};
extern "C" int strcmp(const char*, const char*);
#pragma intrinsic(strcmp)
struct Tree_14133AA00
{
    Node_14133AA00* pRoot;                  // 0x00: the header is the end node: its parent is the root
    Node_14133AA00* pFirst;                 // 0x08
    Node_14133AA00* pLast;                  // 0x10
    bool bBlack;                            // 0x18
    unsigned long long nCount;              // 0x20

    Node_14133AA00* End() { return (Node_14133AA00*)this; }
    static __forceinline bool Less(const Key_14133AA00* pA, const Key_14133AA00* pB) { return strcmp(pA->szName, pB->szName) < 0; }
    Result_14133AA00 Insert(Key_14133AA00* const& pKey);
    __forceinline Node_14133AA00* InsertAt(Node_14133AA00** ppLink, Node_14133AA00* pParent, Key_14133AA00* const& pKey)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        typedef void* (*AllocAligned_t)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
        const AllocAligned_t pfnAlloc = (*(AllocAligned_t**)pAllocator)[1];
        Node_14133AA00* pNode = (Node_14133AA00*)pfnAlloc(pAllocator, sizeof(Node_14133AA00), 0x10);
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
            if (pParent == pFirst && ppLink == (Node_14133AA00**)&pParent->pLeft)
                pFirst = pNode;
            if (pParent == pLast && ppLink == (Node_14133AA00**)&pParent->pRight)
                pLast = pNode;
        }
        sub_00000001400BD060((RBNode_1400BD060**)this, pNode);
        return pNode;
    }
};

// 0x000000014133AA00
Result_14133AA00 Tree_14133AA00::Insert(Key_14133AA00* const& pKey)
{
    Result_14133AA00 tResult;
    Node_14133AA00* pParent = End();
    Node_14133AA00* pAt = pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(pKey, pAt->pKey);
        pAt = (Node_14133AA00*)(bLess ? pAt->pLeft : pAt->pRight);
    }
    Node_14133AA00* pFound;
    Node_14133AA00** ppLink;
    if (bLess)
    {
        if (pParent != pFirst)
        {
            pFound = (Node_14133AA00*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
            if (!Less(pFound->pKey, pKey))
                goto Found;
        }
        ppLink = (Node_14133AA00**)&pParent->pLeft;
        pFound = pParent;
    }
    else
    {
        const bool bGreater = Less(pParent->pKey, pKey);
        _ReadWriteBarrier();
        pFound = pParent;
        if (!bGreater)
            goto Found;
        ppLink = (Node_14133AA00**)&pParent->pRight;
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
