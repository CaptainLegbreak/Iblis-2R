// Counts one more use on a node and, first, on every node above it (parent at +8, count at +0x10).

struct sub_0000000140B29210_Node
{
    void* pUnk0x00;                                  // +0x00
    sub_0000000140B29210_Node* pParent;              // +0x08
    int nCount;                                      // +0x10
};

// 0x0000000140B29210
void sub_0000000140B29210(sub_0000000140B29210_Node* pNode)
{
    if (pNode->pParent)
        sub_0000000140B29210(pNode->pParent);
    ++pNode->nCount;
}
