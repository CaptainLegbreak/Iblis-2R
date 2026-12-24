struct Node_140A55300;

bool sub_0000000140A47560(void* p1, void* p2);   // 0x0000000140A47560
// iblis: differs its result is tested here (returns whether the node is set)
void sub_0000000140A47DD0(Node_140A55300* pNode, Node_140A55300* pOther, int nFlags);   // 0x0000000140A47DD0
void sub_0000000140A489B0(Node_140A55300* pNode);   // 0x0000000140A489B0

struct Source_140A71EC0
{
    unsigned char aUnknown00[0x10];
    unsigned char tNode[0x40];   // 0x10
    bool bValid;                 // 0x50
};

// Copies the source's node into the output when it is valid and set, otherwise resets the output.
// 0x0000000140A71EC0
Node_140A55300* sub_0000000140A71EC0(Source_140A71EC0* pSource, void* pArg1, void* pArg2, Node_140A55300* pOut)
{
    if (pSource->bValid && sub_0000000140A47560(pSource->tNode, pArg1))
    {
        sub_0000000140A47DD0(pOut, reinterpret_cast<Node_140A55300*>(pSource->tNode), 0);
        return pOut;
    }
    sub_0000000140A489B0(pOut);
    return pOut;
}
