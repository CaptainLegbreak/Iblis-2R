// Move constructor: copies the leading values, takes the other's tree by swapping with an empty one, moves the small
// array (8 inline slots) and copies the trailing values.
struct TreeNode_14057D460
{
    TreeNode_14057D460* pParent;            // 0x00
    TreeNode_14057D460* pLeft;              // 0x08
    TreeNode_14057D460* pRight;             // 0x10
    char nColor;                            // 0x18
};

// A red-black tree whose anchor node lives inside it.
struct Tree_14057D460
{
    TreeNode_14057D460 tAnchor;             // 0x00
    unsigned long long nSize;               // 0x20

    Tree_14057D460()
    {
        tAnchor.pLeft = &tAnchor;
        nSize = 0;
        tAnchor.pParent = nullptr;
        tAnchor.nColor = 0;
        tAnchor.pRight = &tAnchor;
    }
    void Swap(Tree_14057D460& tOther)
    {
        TreeNode_14057D460 tTemp = tAnchor;
        tAnchor = tOther.tAnchor;
        tOther.tAnchor = tTemp;
        unsigned long long n = nSize;
        nSize = tOther.nSize;
        tOther.nSize = n;   // zero when called from the move constructor
        if (nSize == 0)
        {
            tAnchor.pRight = &tAnchor;
            tAnchor.pLeft = &tAnchor;
        }
        else
            tAnchor.pParent->pParent = &tAnchor;
        if (tOther.nSize == 0)
        {
            tOther.tAnchor.pRight = &tOther.tAnchor;
            tOther.tAnchor.pLeft = &tOther.tAnchor;
        }
        else
            tOther.tAnchor.pParent->pParent = &tOther.tAnchor;
    }
    Tree_14057D460(Tree_14057D460&& tOther) : Tree_14057D460()
    {
        TreeNode_14057D460 tTemp = tAnchor;
        tAnchor = tOther.tAnchor;
        tOther.tAnchor = tTemp;
        nSize = tOther.nSize;
        tOther.nSize = 0;
        if (nSize == 0)
        {
            tAnchor.pRight = &tAnchor;
            tAnchor.pLeft = &tAnchor;
        }
        else
            tAnchor.pParent->pParent = &tAnchor;
        tOther.tAnchor.pRight = &tOther.tAnchor;
        tOther.tAnchor.pLeft = &tOther.tAnchor;
    }
};

// An array that keeps up to 8 elements inside itself.
struct SmallArray_14057D460
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned int aInline[8];                // 0x18

    SmallArray_14057D460() : pData(aInline), nSize(0), nCapacity(8), bNotOwned(1) {}
    SmallArray_14057D460(SmallArray_14057D460&& tOther) : SmallArray_14057D460() { Assign(&tOther); }
    void Assign(SmallArray_14057D460* pOther);   // 0x000000014024D5D0
};

struct Pair_14057D460
{
    float x;
    float y;
};

struct Value_14057D460
{
    Pair_14057D460 d00;                             // 0x00
    int n08;                                // 0x08
    Tree_14057D460 tTree;                   // 0x10
    SmallArray_14057D460 tArray;            // 0x38
    bool b70;                               // 0x70
    int n74;                                // 0x74
    Pair_14057D460 d78;                             // 0x78
    int n80;                                // 0x80

    Value_14057D460(Value_14057D460&& o);
};

// 0x000000014057D460
Value_14057D460::Value_14057D460(Value_14057D460&& o)
    : d00(o.d00), n08(o.n08), tTree(static_cast<Tree_14057D460&&>(o.tTree)),
      tArray(static_cast<SmallArray_14057D460&&>(o.tArray)), b70(o.b70), n74(o.n74), d78(o.d78), n80(o.n80)
{
}
