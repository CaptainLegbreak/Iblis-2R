// iblis: std:c++17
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

struct SetNode_140C95880
{
    SetNode_140C95880* pParent;             // 0x00
    SetNode_140C95880* pLeft;               // 0x08
    SetNode_140C95880* pRight;              // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    unsigned short nKey;                    // 0x20
};
struct InsertResult_140C95880
{
    SetNode_140C95880* pNode;
    bool bInserted;
};
struct RBTree_1407AF620;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the id.
__declspec(noalias) unsigned long long sub_0000000140C97F70(RBTree_1407AF620* pTree, const unsigned short& nId);   // 0x0000000140C97F70
struct Set_140C95880
{
    SetNode_140C95880* pRoot;               // 0x00
    SetNode_140C95880* pLeftmost;           // 0x08
    SetNode_140C95880* pRightmost;          // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    SetNode_140C95880* End() { return (SetNode_140C95880*)this; }
    __forceinline SetNode_140C95880* Find(const unsigned short& nKey)
    {
        SetNode_140C95880* pResult = End();
        SetNode_140C95880* pAt = pRoot;
        while (pAt)
        {
            if (!(pAt->nKey < nKey))
            {
                pResult = pAt;
                pAt = pAt->pLeft;
            }
            else
                pAt = pAt->pRight;
        }
        if (pResult == End() || nKey < pResult->nKey)
            return End();
        return pResult;
    }
    __forceinline InsertResult_140C95880 Insert(const unsigned short& nKey);
};
struct Filter_140C978B0
{
    char unk0x00[0x58];
    Set_140C95880 tShown;                   // 0x58
    char unk0x80[0x8A - 0x80];
    unsigned char nMode;                    // 0x8A

    void sub_0000000140C978B0();            // 0x0000000140C978B0
    void sub_0000000140C97540();            // 0x0000000140C97540
    void sub_0000000140C97B10();            // 0x0000000140C97B10
    void sub_0000000140C95880(unsigned short nKey);
};
inline bool Less(const unsigned short& a, const unsigned short& b) { return a < b; }

// Finds the link that a new key hangs on, and its parent. Returns null when the key is there already: pFound is its node.
__forceinline SetNode_140C95880** FindLink(Set_140C95880* pTree, const unsigned short& tKey, SetNode_140C95880*& pParentOut, SetNode_140C95880*& pFound)
{
    SetNode_140C95880* pParent = (SetNode_140C95880*)pTree;
    SetNode_140C95880* pAt = pTree->pRoot;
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
        SetNode_140C95880* const pBefore = (SetNode_140C95880*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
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
__forceinline SetNode_140C95880* InsertAt(Set_140C95880* pTree, SetNode_140C95880** ppLink, SetNode_140C95880* pParent, const unsigned short& nKey)
{
    SetNode_140C95880* pNew = (SetNode_140C95880*)sub_0000000140B3AC60()->Allocate(sizeof(SetNode_140C95880), 0x10);
    pNew->nKey = nKey;
    ++pTree->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (SetNode_140C95880*)pTree)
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

InsertResult_140C95880 Set_140C95880::Insert(const unsigned short& nKey)
{
    SetNode_140C95880* pParent;
    SetNode_140C95880* pFound;
    SetNode_140C95880** const ppLink = FindLink(this, nKey, pParent, pFound);
    InsertResult_140C95880 r;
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

// Shows an id of the filter or hides it again, then fills the rows of the page that is open.
// 0x0000000140C95880
void Filter_140C978B0::sub_0000000140C95880(unsigned short nKey)
{
    if (tShown.Find(nKey) != tShown.End())
        sub_0000000140C97F70(reinterpret_cast<RBTree_1407AF620*>(&tShown), nKey);
    else
        tShown.Insert(nKey);
    switch (nMode)
    {
    case 0:
        sub_0000000140C97B10();
        break;
    case 1:
        sub_0000000140C97540();
        break;
    case 2:
        sub_0000000140C978B0();
        break;
    }
}
