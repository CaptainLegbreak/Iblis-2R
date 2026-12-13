struct Node_140236BA0
{
    char pad0[0x128];
    Node_140236BA0* pChildren;
    unsigned long long nChildren;
    char pad138[0x140 - 0x138];
};

// Counts a node and every node below it.
// 0x0000000140236BA0
unsigned long long sub_0000000140236BA0(Node_140236BA0* pNode)
{
    unsigned long long nCount = 1;
    for (int i = 0; i < pNode->nChildren; ++i)
    {
        nCount += sub_0000000140236BA0(&pNode->pChildren[i]);
    }
    return nCount;
}
