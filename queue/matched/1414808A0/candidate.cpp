struct Tree;
template <class T> inline void SwapValues(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}
void sub_00000001400E8000(Tree* pTree);   // 0x00000001400E8000

struct TreeNode_1414808A0
{
    void* pParent;                          // 0x00
};

struct Anchor_1414808A0
{
    TreeNode_1414808A0* pRoot;              // 0x00
    Anchor_1414808A0* pLeft;                // 0x08
    Anchor_1414808A0* pRight;               // 0x10
    char nColor;                            // 0x18
};

struct Tree_1414808A0
{
    Anchor_1414808A0 tAnchor;               // 0x00
    unsigned long long nSize;               // 0x20

    Tree_1414808A0()
    {
        tAnchor.pRoot = nullptr;
        tAnchor.pLeft = &tAnchor;
        tAnchor.pRight = &tAnchor;
        tAnchor.nColor = 0;
        nSize = 0;
    }

    ~Tree_1414808A0()
    {
        sub_00000001400E8000((Tree*)this);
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

    void Swap(Tree_1414808A0& tOther)
    {
        SwapValues(tAnchor, tOther.tAnchor);
        SwapValues(nSize, tOther.nSize);
        FixAnchor();
        tOther.FixAnchor();
    }
};

struct Object_1414808A0
{
    void* pVtbl;                            // 0x00
    Tree_1414808A0 tTree;                   // 0x08
};

// Empties the tree by swapping it with an empty one and freeing the old nodes.
// 0x00000001414808A0
void sub_00000001414808A0(Object_1414808A0* pObject)
{
    Tree_1414808A0 tEmpty;
    pObject->tTree.Swap(tEmpty);
}
