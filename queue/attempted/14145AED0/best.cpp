// 0x000000014145AED0  lane 2r-djd1
// Move constructor of an intrusive tree whose header node is the tree itself: starts empty, swaps headers
// with the source, takes its count, re-points the root's parent at the new header, and leaves the source empty.

struct Node_14145AED0
{
    Node_14145AED0* pParent;                    // 0x00
    Node_14145AED0* pLeft;                      // 0x08
    Node_14145AED0* pRight;                     // 0x10
    bool bColor;                                // 0x18
};

struct Tree_14145AED0
{
    Node_14145AED0 tHeader;                     // 0x00
    unsigned long long nCount;                  // 0x20

    Tree_14145AED0(Tree_14145AED0&& tRight);
};

// 0x000000014145AED0
Tree_14145AED0::Tree_14145AED0(Tree_14145AED0&& tRight)
    : nCount(0)
{
    tHeader.pLeft = &tHeader;
    tHeader.pParent = nullptr;
    tHeader.bColor = false;
    tHeader.pRight = &tHeader;

    Node_14145AED0 tTemp = tRight.tHeader;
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
