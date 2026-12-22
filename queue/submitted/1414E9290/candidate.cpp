// Not original: the _ReadWriteBarrier() calls make no instructions; they keep the stores in the original's order. The original
// sets the first tree's right end a little earlier than the second's, hence bRightFirst.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

    __forceinline void clear(bool bRightFirst)
    {
        sub_00000001414E9630(this, tAnchor.pRoot);
        if (bRightFirst)
        {
        _ReadWriteBarrier();
            tAnchor.pRight = Self();
            _ReadWriteBarrier();
            nSize = 0;
            _ReadWriteBarrier();
            tAnchor.pRoot = nullptr;
            tAnchor.pLeft = Self();
        }
        else
        {
            nSize = 0;
            tAnchor.pRoot = nullptr;
            tAnchor.pRight = Self();
            tAnchor.pLeft = Self();
            _ReadWriteBarrier();
        }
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
        _ReadWriteBarrier();
        nSize = tOther.nSize;
        tOther.nSize = 0;
        FixAnchor();
        tOther.tAnchor.pLeft = tOther.Self();
        tOther.tAnchor.pRight = tOther.Self();
    }

    __forceinline void Move(Tree_1414E9290& tOther, bool bRightFirst)
    {
        clear(bRightFirst);
        TakeFrom(tOther);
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
    tFirst.Move(tOther.tFirst, true);
    tSecond.Move(tOther.tSecond, false);
    return *this;
}
