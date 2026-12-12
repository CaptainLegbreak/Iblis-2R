struct Node_140A0AC50
{
    char _pad00[0x08];
    unsigned int nFlags;            // 0x08
};

int sub_0000000140A0A850(Node_140A0AC50* pNode, int bSet, void* pArg, bool bFlag);   // 0x0000000140A0A850

// 0x0000000140A0AC50
int sub_0000000140A0AC50(Node_140A0AC50* pNode, int bSet, void* pArg)
{
    const int nResult = sub_0000000140A0A850(pNode, bSet, pArg, true);
    if (nResult != 0)
    {
        return nResult;
    }
    if (bSet)
    {
        pNode->nFlags |= 0x8000;
    }
    else
    {
        pNode->nFlags &= ~0x8000u;
    }
    return 0;
}
