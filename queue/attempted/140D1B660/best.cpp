// iblis: std:c++17
// Inserts a byte key into a red-black tree set unless it is already there; returns the node holding the key and
// whether it was inserted.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Both defined here (static, not inlined) so the compiler knows which registers they keep, as LTCG did.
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
static __declspec(noinline) void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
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

struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};

// Steps a tree iterator back to the previous node.
// 0x00000001400B0EC0
static __declspec(noinline) TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode)
{
    TreeNode_1400B0EC0* pResult;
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


struct SetNode_140D1B660
{
    SetNode_140D1B660* pParent;             // 0x00
    SetNode_140D1B660* pLeft;               // 0x08
    SetNode_140D1B660* pRight;              // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    unsigned char nKey;                     // 0x20
};

struct InsertResult_140D1B660
{
    SetNode_140D1B660* pNode;
    bool bInserted;
};

struct Set_140D1B660
{
    SetNode_140D1B660* pRoot;               // 0x00
    SetNode_140D1B660* pLeftmost;           // 0x08
    SetNode_140D1B660* pRightmost;          // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    InsertResult_140D1B660 Insert(const unsigned char& nKey);
};

inline void InsertImpl_140D1B660(Set_140D1B660* pSet, InsertResult_140D1B660* pResult, const unsigned char& nKey)
{
    SetNode_140D1B660* pParent = (SetNode_140D1B660*)pSet;
    SetNode_140D1B660* pFound;
    SetNode_140D1B660** ppSlot;
    SetNode_140D1B660* pNode = pSet->pRoot;
    if (pNode)
    {
        unsigned char nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = nKey < nNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (nKey >= nNodeKey)
        {
            pFound = pParent;
            if (nKey <= nNodeKey)
                goto Exists;
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pSet->pLeftmost)
    {
        pFound = (SetNode_140D1B660*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pFound->nKey >= nKey)
            goto Exists;
    }
    ppSlot = &pParent->pLeft;
    pFound = pParent;
Found:
    if (ppSlot)
    {
        SetNode_140D1B660* pNew = (SetNode_140D1B660*)sub_0000000140BB4BD0()->Allocate(sizeof(SetNode_140D1B660), 0x10);
        pNew->nKey = nKey;
        ++pSet->nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (SetNode_140D1B660*)pSet)
        {
            pSet->pRoot = pNew;
            pSet->pLeftmost = pNew;
            pSet->pRightmost = pNew;
        }
        else
        {
            *ppSlot = pNew;
            if (pParent == pSet->pLeftmost && ppSlot == &pParent->pLeft)
                pSet->pLeftmost = pNew;
            if (pParent == pSet->pRightmost && ppSlot == &pParent->pRight)
                pSet->pRightmost = pNew;
        }
        sub_00000001400BD060((RBNode_1400BD060**)pSet, (RBNode_1400BD060*)pNew);
        pResult->pNode = pNew;
        pResult->bInserted = true;
        return;
    }
Exists:
    pResult->pNode = pFound;
    pResult->bInserted = false;
    return;
}

// 0x0000000140D1B660
InsertResult_140D1B660 Set_140D1B660::Insert(const unsigned char& nKey)
{
    InsertResult_140D1B660 tResult;
    InsertImpl_140D1B660(this, &tResult, nKey);
    return tResult;
}
