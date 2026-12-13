// 0x00000001414E9500  lane 2r-djd1
// Move constructor of an intrusive tree whose header node is the tree itself: starts empty, swaps headers
// with the source, takes its count, re-points the root's parent at the new header, and leaves the source empty.

struct Node_1414E9500
{
    Node_1414E9500* pParent;                    // 0x00
    Node_1414E9500* pLeft;                      // 0x08
    Node_1414E9500* pRight;                     // 0x10
    bool bColor;                                // 0x18
};

struct Tree_1414E9500
{
    Node_1414E9500 tHeader;                     // 0x00
    unsigned long long nCount;                  // 0x20

    Tree_1414E9500(Tree_1414E9500&& tRight);
};

// 0x00000001414E9500
Tree_1414E9500::Tree_1414E9500(Tree_1414E9500&& tRight)
    : nCount(0)
{
    tHeader.pLeft = &tHeader;
    tHeader.pParent = nullptr;
    tHeader.bColor = false;
    tHeader.pRight = &tHeader;

    Node_1414E9500 tTemp = tRight.tHeader;
    tRight.tHeader = tHeader;
    tHeader = tTemp;

    nCount = tRight.nCount;
    tRight.nCount = 0;
    if (nCount == 0)
    {
        tHeader.pRight = &tHeader;
        tHeader.pLeft = &tHeader;
    }
    else
    {
        tHeader.pParent->pParent = &tHeader;
    }
    tRight.tHeader.pRight = &tRight.tHeader;
    tRight.tHeader.pLeft = &tRight.tHeader;
}
