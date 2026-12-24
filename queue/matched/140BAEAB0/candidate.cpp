struct Node_140BAEAB0
{
    bool bSkip;                             // 0x00
    int nId;                                // 0x04
    Node_140BAEAB0* pChildren;              // 0x08
    unsigned long long nChildren;           // 0x10
    void* pUnknown18;                       // 0x18
};

// Searches the node and its subtree for the id: returns the node itself when it has the id, otherwise the direct child whose subtree holds it; skipped nodes never match.
// 0x0000000140BAEAB0
Node_140BAEAB0* sub_0000000140BAEAB0(Node_140BAEAB0* pNode, int nId)
{
    if (pNode->bSkip)
        return 0;
    if (pNode->nId == nId)
        return pNode;
    Node_140BAEAB0* pEnd = pNode->pChildren + pNode->nChildren;
    for (Node_140BAEAB0* pChild = pNode->pChildren; pChild != pEnd; ++pChild)
    {
        if (sub_0000000140BAEAB0(pChild, nId))
            return pChild;
    }
    return 0;
}
