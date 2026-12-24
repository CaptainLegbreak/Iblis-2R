// Walks a complete binary tree stored level by level in order (left subtree, node, right subtree) and writes, for each
// node, the running weight total before and after adding the node's weight.
struct Entry_141053B90
{
    int n00;                                // 0x00
    float fWeight;                          // 0x04
};

struct Tree_141053B90
{
    Entry_141053B90* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Ranges_141053B90
{
    float* pBounds;                         // 0x00, two per node: start and end of its range
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000141053B90
__declspec(noinline) void sub_0000000141053B90(Tree_141053B90* pTree, Ranges_141053B90* pRanges, unsigned int nNode, int nDepth, float* __restrict pTotal)
{
    unsigned int nIndex = nNode - 1 + (1 << nDepth);
    if (nIndex >= pTree->nCount)
        return;
    sub_0000000141053B90(pTree, pRanges, 2 * nNode, nDepth + 1, pTotal);
    float fTotal = *pTotal;
    pRanges->pBounds[2 * nIndex] = fTotal;
    fTotal += pTree->pEntries[nIndex].fWeight;
    pRanges->pBounds[2 * nIndex + 1] = fTotal;
    *pTotal = fTotal;
    sub_0000000141053B90(pTree, pRanges, 2 * nNode + 1, nDepth + 1, pTotal);
}
}

// Fills the ranges for the whole tree: the root's left subtree from 0, then the root's own range, then its right
// subtree.
// 0x0000000141053C50
void sub_0000000141053C50(Tree_141053B90* pTree, Ranges_141053B90* pRanges)
{
    float fTotal = 0.0f;
    if (pTree->nCount > 0)
    {
        sub_0000000141053B90(pTree, pRanges, 0, 1, &fTotal);
        float fRunning = fTotal;
        pRanges->pBounds[0] = fRunning;
        fRunning += pTree->pEntries[0].fWeight;
        pRanges->pBounds[1] = fRunning;
        fTotal = fRunning;
        sub_0000000141053B90(pTree, pRanges, 1, 1, &fTotal);
    }
}
