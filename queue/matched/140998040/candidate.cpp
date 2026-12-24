struct Node_140998040
{
    char _pad00[0x08];
    unsigned int nFlags;            // 0x08
};

int sub_0000000140997C40(Node_140998040* pNode, int bSet, void* pArg, bool bFlag);   // 0x0000000140997C40

// 0x0000000140998040
int sub_0000000140998040(Node_140998040* pNode, int bSet, void* pArg)
{
    const int nResult = sub_0000000140997C40(pNode, bSet, pArg, true);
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
