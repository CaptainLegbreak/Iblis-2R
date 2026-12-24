struct Node_140226CB0
{
    short nParent;                  // 0x00
    short nFirstChild;              // 0x02
    unsigned char aUnknown04[4];
};

extern const Node_140226CB0 g_000000014156E0A0[];   // 0x000000014156E0A0

void sub_000000014075C470(void* pWriter, unsigned int nBits, int nCount);   // 0x000000014075C470

// Writes the path from the root down to the node: one bit per step, set when the step is the parent's first child.
// 0x0000000140226CB0
void sub_0000000140226CB0(void* pWriter, int nNode)
{
    const Node_140226CB0* pNode = &g_000000014156E0A0[nNode];
    if (pNode->nParent == -1)
        return;
    sub_0000000140226CB0(pWriter, pNode->nParent);
    sub_000000014075C470(pWriter, g_000000014156E0A0[pNode->nParent].nFirstChild == nNode, 1);
}
