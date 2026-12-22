// A position: an offset, relative to an owner's base (+0x54) when there is one.
struct Owner_140820B60
{
    char pad00[0x54];
    unsigned int nBase;                     // 0x54
};
struct Pos_140820B60
{
    Owner_140820B60* pOwner;                // 0x00
    unsigned long long nOffset;             // 0x08
};

inline bool Less_140820B60(const Pos_140820B60& a, const Pos_140820B60& b)
{
    if (a.pOwner && b.pOwner)
        return a.pOwner->nBase + a.nOffset < b.pOwner->nBase + b.nOffset;
    if (a.pOwner)
        return a.pOwner->nBase + a.nOffset <= b.nOffset;
    if (b.pOwner)
        return b.pOwner->nBase + b.nOffset < a.nOffset;
    return a.nOffset < b.nOffset;
}

// An intrusive tree hook (parent, left, right), placed right after its entry's position.
struct Node_140820B60
{
    Node_140820B60* pParent;                // 0x00
    Node_140820B60* pLeft;                  // 0x08
    Node_140820B60* pRight;                 // 0x10

    const Pos_140820B60& Key() const { return *(const Pos_140820B60*)((const char*)this - sizeof(Pos_140820B60)); }
};

inline Node_140820B60* Next_140820B60(Node_140820B60* pNode)
{
    if (Node_140820B60* pRight = pNode->pRight)
    {
        while (pRight->pLeft)
            pRight = pRight->pLeft;
        return pRight;
    }
    Node_140820B60* pParent = pNode->pParent;
    while (pNode == pParent->pRight)
    {
        pNode = pParent;
        pParent = pParent->pParent;
    }
    return pNode->pRight != pParent ? pParent : pNode;
}

struct Range_140820B60
{
    Node_140820B60* pFirst;
    Node_140820B60* pSecond;

    Range_140820B60(Node_140820B60* p1, Node_140820B60* p2) : pFirst(p1), pSecond(p2) {}
};

// A set of entries ordered by position; the header's parent is the root.
struct Tree_140820B60
{
    Node_140820B60 tHeader;

    Range_140820B60 EqualRange(const Pos_140820B60& tKey);
};

// 0x0000000140820B60
Range_140820B60 Tree_140820B60::EqualRange(const Pos_140820B60& tKey)
{
    Node_140820B60* pBound = &tHeader;
    Node_140820B60* pNode = tHeader.pParent;
    while (pNode)
    {
        if (Less_140820B60(pNode->Key(), tKey))
            pNode = pNode->pRight;
        else if (Less_140820B60(tKey, pNode->Key()))
        {
            pBound = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            return Range_140820B60(pNode, Next_140820B60(pNode));
        }
    }
    return Range_140820B60(pBound, pBound);
}
