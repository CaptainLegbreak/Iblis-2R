struct Node_1401F1E50
{
    char pad0[0x128];
    Node_1401F1E50* pChildren;
    unsigned long long nChildren;
    char pad138[0x140 - 0x138];
};

// Counts a node and every node below it.
// 0x00000001401F1E50
unsigned long long sub_00000001401F1E50(Node_1401F1E50* pNode)
{
    unsigned long long nCount = 1;
    for (int i = 0; i < pNode->nChildren; ++i)
    {
        nCount += sub_00000001401F1E50(&pNode->pChildren[i]);
    }
    return nCount;
}
