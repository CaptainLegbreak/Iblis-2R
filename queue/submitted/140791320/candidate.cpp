struct Node_140791320
{
    char unk0x00[0x28];
    int nParent;                            // 0x28
    int nChild1;                            // 0x2C
    int nChild2;                            // 0x30
    int nHeight;                            // 0x34
    char unk0x38[8];
};

struct Tree_140791320
{
    Node_140791320* pNodes;                 // 0x00
    int nCapacity;                          // 0x08
    char unk0x0C[8];
    int nRoot;                              // 0x14
    int n18;                                // 0x18
    int nNext;                              // 0x1C
};

void sub_0000000140790700(Tree_140791320* pTree, int nLeaf);   // 0x0000000140790700
void sub_0000000140790F60(Tree_140791320* pTree, int nLeaf);   // 0x0000000140790F60

inline int Max_140791320(int a, int b) { return a > b ? a : b; }

// Takes the next nCount leaves out of the tree in turn and puts them back in, which keeps it balanced over time.
// 0x0000000140791320
void sub_0000000140791320(Tree_140791320* pTree, int nCount)
{
    if (pTree->nRoot == -1)
        return;
    for (int i = 0; i < nCount; ++i)
    {
        const Node_140791320* pNodes = pTree->pNodes;
        while (pNodes[pTree->nNext].nHeight == -1)
            pTree->nNext = (pTree->nNext + 1) % pTree->nCapacity;
        sub_0000000140790700(pTree, pTree->nNext);
        sub_0000000140790F60(pTree, pTree->nNext);
        int nNode = pTree->pNodes[pTree->nNext].nParent;
        while (nNode != -1)
        {
            Node_140791320* pAll = pTree->pNodes;
            Node_140791320* pNode = &pAll[nNode];
            int nHeight1 = pAll[pNode->nChild1].nHeight;
            int nHeight2 = pAll[pNode->nChild2].nHeight;
            pNode->nHeight = 1 + Max_140791320(nHeight1, nHeight2);
            nNode = pNode->nParent;
        }
        pTree->nNext = (pTree->nNext + 1) % pTree->nCapacity;
    }
}
