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

// 0x00000001410D7E60
void sub_00000001410D7E60(Tree_1410D7E60* pTree, Ranges_1410D7E60* pRanges, unsigned int nNode, int nDepth, float* pTotal)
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
