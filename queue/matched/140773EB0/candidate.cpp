struct Node_140773EB0
{
    char pad_0000[0x80];            // 0x000
    bool bReady;                    // 0x080
    char pad_0081[0xbf];            // 0x081
    Node_140773EB0* pFirstChild;    // 0x140
    char pad_0148[0x8];             // 0x148
    Node_140773EB0* pNextSibling;   // 0x150
};

// 0x0000000140773EB0
bool sub_0000000140773EB0(Node_140773EB0* pNode)
{
    if (!pNode->bReady)
        return false;
    for (Node_140773EB0* pChild = pNode->pFirstChild; pChild; pChild = pChild->pNextSibling)
    {
        if (!sub_0000000140773EB0(pChild))
            return false;
    }
    return true;
}
