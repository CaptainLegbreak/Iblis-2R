// Walks a complete binary tree stored level by level in order (left subtree, node, right subtree) and writes, for each
// node, the running weight total before and after adding the node's weight.
struct Entry_1410D7E60
{
    int n00;                                // 0x00
    float fWeight;                          // 0x04
};

struct Tree_1410D7E60
{
    Entry_1410D7E60* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Ranges_1410D7E60
{
    float* pBounds;                         // 0x00, two per node: start and end of its range
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001410D7E60
__declspec(noinline) void sub_00000001410D7E60(Tree_1410D7E60* pTree, Ranges_1410D7E60* pRanges, unsigned int nNode, int nDepth, float* __restrict pTotal)
{
    unsigned int nIndex = nNode - 1 + (1 << nDepth);
    if (nIndex >= pTree->nCount)
        return;
    sub_00000001410D7E60(pTree, pRanges, 2 * nNode, nDepth + 1, pTotal);
    float fTotal = *pTotal;
    pRanges->pBounds[2 * nIndex] = fTotal;
    fTotal += pTree->pEntries[nIndex].fWeight;
    pRanges->pBounds[2 * nIndex + 1] = fTotal;
    *pTotal = fTotal;
    sub_00000001410D7E60(pTree, pRanges, 2 * nNode + 1, nDepth + 1, pTotal);
}
}

// Fills the ranges for the whole tree: the root's left subtree from 0, then the root's own range, then its right
// subtree.
// 0x00000001410D7F20
void sub_00000001410D7F20(Tree_1410D7E60* pTree, Ranges_1410D7E60* pRanges)
{
    float fTotal = 0.0f;
    if (pTree->nCount > 0)
    {
        sub_00000001410D7E60(pTree, pRanges, 0, 1, &fTotal);
        float fRunning = fTotal;
        pRanges->pBounds[0] = fRunning;
        fRunning += pTree->pEntries[0].fWeight;
        pRanges->pBounds[1] = fRunning;
        fTotal = fRunning;
        sub_00000001410D7E60(pTree, pRanges, 1, 1, &fTotal);
    }
}
