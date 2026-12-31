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


// A piece of a large block: the block and the place in it, as kept in front of a node of the set.
struct Block_1407AF7E0
{
    char pad00[0x54];
    unsigned int nStart;                    // 0x54: added to a place in it
};
struct Place_1407AF7E0
{
    Block_1407AF7E0* pBlock;                // 0x00
    unsigned long long nPlace;              // 0x08
};
typedef RBNode_1400A60F0 Node;
static __forceinline bool IsBefore(const Place_1407AF7E0& a, const Place_1407AF7E0& b)
{
    if (a.pBlock && b.pBlock)
        return a.pBlock->nStart + a.nPlace < b.pBlock->nStart + b.nPlace;
    if (a.pBlock)
        return a.pBlock->nStart + a.nPlace <= b.nPlace;
    if (b.pBlock)
        return b.pBlock->nStart + b.nPlace < a.nPlace;
    return a.nPlace < b.nPlace;
}
inline const Place_1407AF7E0& PlaceOf(const Node* pNode) { return ((const Place_1407AF7E0*)pNode)[-1]; }
struct InsertResult_1407AF7E0
{
    Node* pNode;                            // 0x00
    bool bInserted;                         // 0x08
};
struct Set_1407AF7E0
{
    Node* pRoot;                            // 0x00
    Node* pLeftmost;                        // 0x08
    Node* pRightmost;                       // 0x10

    InsertResult_1407AF7E0 sub_00000001407AF7E0(Node* pNew);
};
inline Node* Previous(Node* p)
{
    if (!p->bBlack && p->pParent->pParent == p)
        return p->pRight;
    if (p->pLeft)
    {
        Node* q = p->pLeft;
        while (q->pRight)
            q = q->pRight;
        return q;
    }
    Node* pAt = p;
    Node* pUp = pAt->pParent;
    while (pAt == pUp->pLeft)
    {
        pAt = pUp;
        pUp = pAt->pParent;
    }
    return pUp;
}
__forceinline void InsertAt(Set_1407AF7E0* pSet, Node* pParent, Node* pNew, bool bLeft)
{
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (Node*)pSet)
    {
        pSet->pRoot = pNew;
        pSet->pRightmost = pNew;
        pSet->pLeftmost = pNew;
    }
    else if (bLeft)
    {
        pParent->pLeft = pNew;
        if (pParent == pSet->pLeftmost)
            pSet->pLeftmost = pNew;
    }
    else
    {
        pParent->pRight = pNew;
        if (pParent == pSet->pRightmost)
            pSet->pRightmost = pNew;
    }
    sub_00000001400A60F0((Node**)pSet, pNew);
}
// Puts a node into the set in the order of its place unless the same place is there; the result names the
// new node or the one found.
// 0x00000001407AF7E0
InsertResult_1407AF7E0 Set_1407AF7E0::sub_00000001407AF7E0(Node* pNew)
{
    Node* pParent = (Node*)this;
    Node* pAt = pRoot;
    bool bLeft = true;
    const Place_1407AF7E0& tKey = PlaceOf(pNew);
    while (pAt)
    {
        pParent = pAt;
        bLeft = IsBefore(tKey, PlaceOf(pAt));
        pAt = bLeft ? pAt->pLeft : pAt->pRight;
    }
    if (bLeft)
    {
        if (pParent == pLeftmost)
        {
            InsertAt(this, pParent, pNew, true);
            return {pNew, true};
        }
        Node* const pBefore = Previous(pParent);
        if (IsBefore(PlaceOf(pBefore), PlaceOf(pNew)))
        {
            InsertAt(this, pParent, pNew, true);
            return {pNew, true};
        }
        return {pBefore, false};
    }
    if (IsBefore(PlaceOf(pParent), tKey))
    {
        InsertAt(this, pParent, pNew, false);
        return {pNew, true};
    }
    return {pParent, false};
}
