// iblis: std:c++17
// Inserts a byte key into a red-black tree set unless it is already there; returns the node holding the key and
// whether it was inserted.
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


struct SetNode_140C98990
{
    SetNode_140C98990* pParent;             // 0x00
    SetNode_140C98990* pLeft;               // 0x08
    SetNode_140C98990* pRight;              // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    unsigned char nKey;                     // 0x20
};

struct InsertResult_140C98990
{
    SetNode_140C98990* pNode;
    bool bInserted;
};

struct Set_140C98990
{
    SetNode_140C98990* pRoot;               // 0x00
    SetNode_140C98990* pLeftmost;           // 0x08
    SetNode_140C98990* pRightmost;          // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    InsertResult_140C98990 Insert(const unsigned char& nKey);
};

inline bool Less(const unsigned char& a, const unsigned char& b) { return a < b; }

// Finds the link that a new key hangs on, and its parent. Returns null when the key is there already: pFound is its node.
__forceinline SetNode_140C98990** FindLink(Set_140C98990* pTree, const unsigned char& tKey, SetNode_140C98990*& pParentOut, SetNode_140C98990*& pFound)
{
    SetNode_140C98990* pParent = (SetNode_140C98990*)pTree;
    SetNode_140C98990* pAt = pTree->pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->nKey);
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
        SetNode_140C98990* const pBefore = (SetNode_140C98990*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->nKey, tKey))
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        pFound = pBefore;
        return nullptr;
    }
    if (Less(pParent->nKey, tKey))
    {
        pFound = pParent;
        return &pParent->pRight;
    }
    pFound = pParent;
    return nullptr;
}

// Makes the new node and hangs it on its link.
__forceinline SetNode_140C98990* InsertAt(Set_140C98990* pTree, SetNode_140C98990** ppLink, SetNode_140C98990* pParent, const unsigned char& nKey)
{
    SetNode_140C98990* pNew = (SetNode_140C98990*)sub_0000000140B3AC60()->Allocate(sizeof(SetNode_140C98990), 0x10);
    pNew->nKey = nKey;
    ++pTree->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (SetNode_140C98990*)pTree)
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

// 0x0000000140C98990
InsertResult_140C98990 Set_140C98990::Insert(const unsigned char& nKey)
{
    SetNode_140C98990* pParent;
    SetNode_140C98990* pFound;
    SetNode_140C98990** const ppLink = FindLink(this, nKey, pParent, pFound);
    InsertResult_140C98990 r;
    if (!ppLink)
    {
        r.pNode = pFound;
        r.bInserted = false;
        return r;
    }
    r.pNode = InsertAt(this, ppLink, pParent, nKey);
    r.bInserted = true;
    return r;
}
