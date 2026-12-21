struct Node_1414E9630;
void sub_00000001414E9630(void* pTree, Node_1414E9630* pNode);   // 0x00000001414E9630

struct Node_1414E9630
{
    Node_1414E9630* p0;                     // 0x00, the parent
    Node_1414E9630* pRight;                 // 0x08
    Node_1414E9630* pLeft;                  // 0x10
};

// The tree's anchor: the root, the two end links (the anchor itself when empty) and the comparator.
struct Anchor_1414E9290
{
    Node_1414E9630* pRoot;                  // 0x00
    Node_1414E9630* pRight;                 // 0x08
    Node_1414E9630* pLeft;                  // 0x10
    void* p18;                              // 0x18
};

struct Tree_1414E9290
{
    Anchor_1414E9290 tAnchor;               // 0x00
    unsigned long long nSize;               // 0x20

    Node_1414E9630* Self() { return (Node_1414E9630*)this; }

    __forceinline void clear()
    {
        sub_00000001414E9630(this, tAnchor.pRoot);
        tAnchor.pRight = Self();
        nSize = 0;
        tAnchor.pRoot = nullptr;
        tAnchor.pLeft = Self();
    }

    void FixAnchor()
    {
        if (nSize == 0)
        {
            tAnchor.pLeft = Self();
            tAnchor.pRight = Self();
        }
        else
            tAnchor.pRoot->p0 = Self();
    }

    __forceinline void TakeFrom(Tree_1414E9290& tOther)
    {
        Anchor_1414E9290 tAnchorTemp = tAnchor;
        tAnchor = tOther.tAnchor;
        tOther.tAnchor = tAnchorTemp;
        nSize = tOther.nSize;
        tOther.nSize = 0;
        FixAnchor();
        tOther.tAnchor.pLeft = tOther.Self();
        tOther.tAnchor.pRight = tOther.Self();
    }

    __forceinline Tree_1414E9290& operator=(Tree_1414E9290&& tOther)
    {
        clear();
        TakeFrom(tOther);
        return *this;
    }
};

struct TreePair_1414E9290
{
    Tree_1414E9290 tFirst;                  // 0x00
    Tree_1414E9290 tSecond;                 // 0x28

    TreePair_1414E9290& operator=(TreePair_1414E9290&& tOther);
};

// Move assignment: each tree drops its nodes and takes the other's, leaving the other empty.
// 0x00000001414E9290
TreePair_1414E9290& TreePair_1414E9290::operator=(TreePair_1414E9290&& tOther)
{
    tFirst = static_cast<Tree_1414E9290&&>(tOther.tFirst);
    tSecond = static_cast<Tree_1414E9290&&>(tOther.tSecond);
    return *this;
}
