struct Tree;
template <class T> inline void SwapValues(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0

struct TreeNode_14150EEE0
{
    void* pParent;                          // 0x00
};

struct Anchor_14150EEE0
{
    TreeNode_14150EEE0* pRoot;              // 0x00
    Anchor_14150EEE0* pLeft;                // 0x08
    Anchor_14150EEE0* pRight;               // 0x10
    char nColor;                            // 0x18
};

struct Tree_14150EEE0
{
    Anchor_14150EEE0 tAnchor;               // 0x00
    unsigned long long nSize;               // 0x20

    Tree_14150EEE0()
    {
        tAnchor.pRoot = nullptr;
        tAnchor.pLeft = &tAnchor;
        tAnchor.pRight = &tAnchor;
        tAnchor.nColor = 0;
        nSize = 0;
    }

    ~Tree_14150EEE0()
    {
        sub_00000001401046B0((Tree*)this);
    }

    void FixAnchor()
    {
        if (nSize == 0)
        {
            tAnchor.pRight = &tAnchor;
            tAnchor.pLeft = &tAnchor;
        }
        else
            tAnchor.pRoot->pParent = &tAnchor;
    }

    void Swap(Tree_14150EEE0& tOther)
    {
        SwapValues(tAnchor, tOther.tAnchor);
        SwapValues(nSize, tOther.nSize);
        FixAnchor();
        tOther.FixAnchor();
    }
};

struct Object_14150EEE0
{
    void* pVtbl;                            // 0x00
    Tree_14150EEE0 tTree;                   // 0x08
};

// Empties the tree by swapping it with an empty one and freeing the old nodes.
// 0x000000014150EEE0
void sub_000000014150EEE0(Object_14150EEE0* pObject)
{
    Tree_14150EEE0 tEmpty;
    pObject->tTree.Swap(tEmpty);
}
