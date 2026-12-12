struct Node_140ACF090;

void sub_0000000140AC1B60(Node_140ACF090* pNode, Node_140ACF090* pOther, int nFlags);   // 0x0000000140AC1B60

// 0x0000000140ACF090
Node_140ACF090* sub_0000000140ACF090(void* pContext, Node_140ACF090* pOther, Node_140ACF090* pNode, int* pState)
{
    if (*pState <= 0)
    {
        if (pNode != pOther)
            sub_0000000140AC1B60(pNode, pOther, 0);
        else
            *pState = 1;
    }
    return pNode;
}
