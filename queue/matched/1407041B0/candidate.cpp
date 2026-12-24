struct Node_1407041B0
{
    char pad_0000[0x80];            // 0x000
    bool bReady;                    // 0x080
    char pad_0081[0xbf];            // 0x081
    Node_1407041B0* pFirstChild;    // 0x140
    char pad_0148[0x8];             // 0x148
    Node_1407041B0* pNextSibling;   // 0x150
};

// 0x00000001407041B0
bool sub_00000001407041B0(Node_1407041B0* pNode)
{
    if (!pNode->bReady)
        return false;
    for (Node_1407041B0* pChild = pNode->pFirstChild; pChild; pChild = pChild->pNextSibling)
    {
        if (!sub_00000001407041B0(pChild))
            return false;
    }
    return true;
}
