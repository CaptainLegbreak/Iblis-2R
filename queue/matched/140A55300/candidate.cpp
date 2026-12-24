struct Node_140A55300;

void sub_0000000140A47DD0(Node_140A55300* pNode, Node_140A55300* pOther, int nFlags);   // 0x0000000140A47DD0

// 0x0000000140A55300
Node_140A55300* sub_0000000140A55300(void* pContext, Node_140A55300* pOther, Node_140A55300* pNode, int* pState)
{
    if (*pState <= 0)
    {
        if (pNode != pOther)
            sub_0000000140A47DD0(pNode, pOther, 0);
        else
            *pState = 1;
    }
    return pNode;
}
