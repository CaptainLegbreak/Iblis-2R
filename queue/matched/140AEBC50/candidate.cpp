struct Node_140ACF090;

bool sub_0000000140AC12F0(void* p1, void* p2);   // 0x0000000140AC12F0
// iblis: differs its result is tested here (returns whether the node is set)
void sub_0000000140AC1B60(Node_140ACF090* pNode, Node_140ACF090* pOther, int nFlags);   // 0x0000000140AC1B60
void sub_0000000140AC2740(Node_140ACF090* pNode);   // 0x0000000140AC2740

struct Source_140AEBC50
{
    unsigned char aUnknown00[0x10];
    unsigned char tNode[0x40];   // 0x10
    bool bValid;                 // 0x50
};

// Copies the source's node into the output when it is valid and set, otherwise resets the output.
// 0x0000000140AEBC50
Node_140ACF090* sub_0000000140AEBC50(Source_140AEBC50* pSource, void* pArg1, void* pArg2, Node_140ACF090* pOut)
{
    if (pSource->bValid && sub_0000000140AC12F0(pSource->tNode, pArg1))
    {
        sub_0000000140AC1B60(pOut, reinterpret_cast<Node_140ACF090*>(pSource->tNode), 0);
        return pOut;
    }
    sub_0000000140AC2740(pOut);
    return pOut;
}
