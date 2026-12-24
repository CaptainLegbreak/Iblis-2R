// A position: an offset, relative to an owner's base (+0x54) when there is one.
struct Owner_1407AFA40
{
    char pad00[0x54];
    unsigned int nBase;                     // 0x54
};
struct Pos_1407AFA40
{
    Owner_1407AFA40* pOwner;                // 0x00
    unsigned long long nOffset;             // 0x08
};

inline bool Less_1407AFA40(const Pos_1407AFA40& a, const Pos_1407AFA40& b)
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
struct Node_1407AFA40
{
    Node_1407AFA40* pParent;                // 0x00
    Node_1407AFA40* pLeft;                  // 0x08
    Node_1407AFA40* pRight;                 // 0x10

    const Pos_1407AFA40& Key() const { return *(const Pos_1407AFA40*)((const char*)this - sizeof(Pos_1407AFA40)); }
};

inline Node_1407AFA40* Next_1407AFA40(Node_1407AFA40* pNode)
{
    if (Node_1407AFA40* pRight = pNode->pRight)
    {
        while (pRight->pLeft)
            pRight = pRight->pLeft;
        return pRight;
    }
    Node_1407AFA40* pParent = pNode->pParent;
    while (pNode == pParent->pRight)
    {
        pNode = pParent;
        pParent = pParent->pParent;
    }
    return pNode->pRight != pParent ? pParent : pNode;
}

struct Range_1407AFA40
{
    Node_1407AFA40* pFirst;
    Node_1407AFA40* pSecond;

    Range_1407AFA40(Node_1407AFA40* p1, Node_1407AFA40* p2) : pFirst(p1), pSecond(p2) {}
};

// A set of entries ordered by position; the header's parent is the root.
struct Tree_1407AFA40
{
    Node_1407AFA40 tHeader;

    Range_1407AFA40 EqualRange(const Pos_1407AFA40& tKey);
};

// 0x00000001407AFA40
Range_1407AFA40 Tree_1407AFA40::EqualRange(const Pos_1407AFA40& tKey)
{
    Node_1407AFA40* pBound = &tHeader;
    Node_1407AFA40* pNode = tHeader.pParent;
    while (pNode)
    {
        if (Less_1407AFA40(pNode->Key(), tKey))
            pNode = pNode->pRight;
        else if (Less_1407AFA40(tKey, pNode->Key()))
        {
            pBound = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            return Range_1407AFA40(pNode, Next_1407AFA40(pNode));
        }
    }
    return Range_1407AFA40(pBound, pBound);
}
