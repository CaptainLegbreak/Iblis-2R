// iblis: std:c++17
// Inserts a shared object into a red-black tree set, by its address, unless it is already there; returns the node
// holding it and whether it was inserted.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Both defined here (static, not inlined) so the compiler knows which registers they keep, as LTCG did.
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
static __declspec(noinline) void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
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


typedef unsigned long long U64;
#include <atomic>
#include <new>
struct RefCount_14145AD60
{
    void* pVtbl;                            // 0x00
    std::atomic<unsigned int> nUses;        // 0x08

    bool TryAddRef()
    {
        unsigned int nCount = nUses;
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
};
struct Shared_14145AD60
{
    unsigned long long pObject;             // 0x00
    RefCount_14145AD60* pRep;               // 0x08

    Shared_14145AD60(const Shared_14145AD60& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = 0;
    }
};
struct Node_14145AD60
{
    Node_14145AD60* pParent;                // 0x00
    Node_14145AD60* pLeft;                  // 0x08
    Node_14145AD60* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    Shared_14145AD60 tValue;                // 0x20
};
struct InsertResult_14145AD60
{
    Node_14145AD60* pNode;
    bool bInserted;
};
struct Set_14145AD60
{
    Node_14145AD60* pRoot;                  // 0x00
    Node_14145AD60* pLeftmost;              // 0x08
    Node_14145AD60* pRightmost;             // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    InsertResult_14145AD60 Insert(const Shared_14145AD60& tValue);
};
inline bool Less(const unsigned long long& a, const unsigned long long& b) { return a < b; }

// Finds the link that a new key hangs on, and its parent. Returns null when the key is there already: pFound is its node.
__forceinline Node_14145AD60** FindLink(Set_14145AD60* pTree, const unsigned long long& tKey, Node_14145AD60*& pParentOut, Node_14145AD60*& pFound)
{
    Node_14145AD60* pParent = (Node_14145AD60*)pTree;
    Node_14145AD60* pAt = pTree->pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->tValue.pObject);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    pParentOut = pParent;
    if (bLess)
    {
        if (pParent == pTree->pLeftmost)
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        Node_14145AD60* const pBefore = (Node_14145AD60*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->tValue.pObject, tKey))
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        pFound = pBefore;
        return nullptr;
    }
    if (Less(pParent->tValue.pObject, tKey))
    {
        pFound = pParent;
        return &pParent->pRight;
    }
    pFound = pParent;
    return nullptr;
}

// Makes the new node and hangs it on its link.
__forceinline Node_14145AD60* InsertAt(Set_14145AD60* pTree, Node_14145AD60** ppLink, Node_14145AD60* pParent, const Shared_14145AD60& tValue)
{
    Node_14145AD60* pNew = (Node_14145AD60*)sub_0000000140B3AC60()->Allocate(sizeof(Node_14145AD60), 0x10);
    new (&pNew->tValue) Shared_14145AD60(tValue);
    ++pTree->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (Node_14145AD60*)pTree)
    {
        pTree->pRoot = pNew;
        pTree->pLeftmost = pNew;
        pTree->pRightmost = pNew;
    }
    else
    {
        *ppLink = pNew;
        if (pParent == pTree->pLeftmost && ppLink == &pParent->pLeft)
            pTree->pLeftmost = pNew;
        if (pParent == pTree->pRightmost && ppLink == &pParent->pRight)
            pTree->pRightmost = pNew;
    }
    sub_00000001400A60F0((RBNode_1400A60F0**)pTree, (RBNode_1400A60F0*)pNew);
    return pNew;
}

// 0x000000014145AD60
InsertResult_14145AD60 Set_14145AD60::Insert(const Shared_14145AD60& tValue)
{
    Node_14145AD60* pParent;
    Node_14145AD60* pFound;
    Node_14145AD60** const ppLink = FindLink(this, tValue.pObject, pParent, pFound);
    InsertResult_14145AD60 r;
    if (!ppLink)
    {
        r.pNode = pFound;
        r.bInserted = false;
        return r;
    }
    r.pNode = InsertAt(this, ppLink, pParent, tValue);
    r.bInserted = true;
    return r;
}
