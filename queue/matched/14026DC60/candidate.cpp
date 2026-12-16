struct Node_14026DBF0
{
    short nParent;                  // 0x00
    short nFirstChild;              // 0x02
    unsigned char aUnknown04[4];
};

extern const Node_14026DBF0 g_0000000141637F00[];   // 0x0000000141637F00

void sub_00000001407CD3B0(void* pWriter, unsigned int nBits, int nCount);   // 0x00000001407CD3B0

// Writes the path from the root down to the node: one bit per step, set when the step is the parent's first child.
// 0x000000014026DBF0
void sub_000000014026DBF0(void* pWriter, int nNode)
{
    const Node_14026DBF0* pNode = &g_0000000141637F00[nNode];
    if (pNode->nParent == -1)
        return;
    sub_000000014026DBF0(pWriter, pNode->nParent);
    sub_00000001407CD3B0(pWriter, g_0000000141637F00[pNode->nParent].nFirstChild == nNode, 1);
}

// Writes each of the four bytes of the value as its path through the node table.
// 0x000000014026DC60
void sub_000000014026DC60(void* pWriter, unsigned int nValue)
{
    for (unsigned int i = 0; i < 4; i++)
        sub_000000014026DBF0(pWriter, (nValue >> (i * 8)) & 0xFF);
}
