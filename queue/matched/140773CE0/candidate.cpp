struct Node_140773CE0
{
    char aUnk000[0x80];
    bool bEnabled;                          // 0x80
    char aUnk081[0x120 - 0x81];
    bool bHidden;                           // 0x120
    bool bCheckHidden;                      // 0x121
    char aUnk122[0x140 - 0x122];
    Node_140773CE0* pFirstChild;            // 0x140
    char aUnk148[0x150 - 0x148];
    Node_140773CE0* pNextSibling;           // 0x150
};

// 0x0000000140773CE0
bool sub_0000000140773CE0(Node_140773CE0* pNode)
{
    if (!pNode->bEnabled)
    {
        return false;
    }
    if (pNode->bCheckHidden && pNode->bHidden)
    {
        return false;
    }
    for (Node_140773CE0* pChild = pNode->pFirstChild; pChild; pChild = pChild->pNextSibling)
    {
        if (!sub_0000000140773CE0(pChild))
        {
            return false;
        }
    }
    return true;
}
