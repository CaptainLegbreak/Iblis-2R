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


#include <new>

struct Record_1410C3B50
{
    void* aData[0xD8 / 8];

    Record_1410C3B50(const Record_1410C3B50& other);   // 0x00000001410C3B50
};

struct SetNode_1410C3C40
{
    SetNode_1410C3C40* pParent;             // 0x00
    SetNode_1410C3C40* pLeft;               // 0x08
    SetNode_1410C3C40* pRight;              // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    unsigned int nKey;                      // 0x20
    Record_1410C3B50 tValue;                // 0x28
};

struct Pair_1410C3C40
{
    unsigned int nKey;                      // 0x00
    Record_1410C3B50 tValue;                // 0x08
};

struct InsertResult_1410C3C40
{
    SetNode_1410C3C40* pNode;
    bool bInserted;
};

struct Set_1410C3C40
{
    SetNode_1410C3C40* pRoot;               // 0x00
    SetNode_1410C3C40* pLeftmost;           // 0x08
    SetNode_1410C3C40* pRightmost;          // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    InsertResult_1410C3C40 Insert(const Pair_1410C3C40& tPair);
};

// 0x00000001410C3C40
InsertResult_1410C3C40 Set_1410C3C40::Insert(const Pair_1410C3C40& tPair)
{
    InsertResult_1410C3C40 tResult;
    SetNode_1410C3C40* pParent = (SetNode_1410C3C40*)this;
    SetNode_1410C3C40* pFound;
    SetNode_1410C3C40** ppSlot;
    SetNode_1410C3C40* pNode = pRoot;
    if (pNode)
    {
        unsigned int nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = tPair.nKey < nNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (tPair.nKey >= nNodeKey)
        {
            pFound = pParent;
            if (tPair.nKey <= nNodeKey)
                goto Exists;
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pLeftmost)
    {
        pFound = (SetNode_1410C3C40*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (pFound->nKey >= tPair.nKey)
            goto Exists;
    }
    ppSlot = &pParent->pLeft;
    pFound = pParent;
Found:
    if (ppSlot)
    {
        SetNode_1410C3C40* pNew = (SetNode_1410C3C40*)sub_0000000140B3AC60()->Allocate(sizeof(SetNode_1410C3C40), 0x10);
        pNew->nKey = tPair.nKey;
        new (&pNew->tValue) Record_1410C3B50(tPair.tValue);
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (SetNode_1410C3C40*)this)
        {
            pRoot = pNew;
            pLeftmost = pNew;
            pRightmost = pNew;
        }
        else
        {
            *ppSlot = pNew;
            if (pParent == pLeftmost && ppSlot == &pParent->pLeft)
                pLeftmost = pNew;
            if (pParent == pRightmost && ppSlot == &pParent->pRight)
                pRightmost = pNew;
        }
        sub_00000001400A60F0((RBNode_1400A60F0**)this, (RBNode_1400A60F0*)pNew);
        tResult.pNode = pNew;
        tResult.bInserted = true;
        return tResult;
    }
Exists:
    tResult.pNode = pFound;
    tResult.bInserted = false;
    return tResult;
}
