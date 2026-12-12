struct sub_0000000140AE1590_Mask { int nKey; int nBits; };
int sub_0000000141434710(int nValue, int nKey);   // 0x0000000141434710

// 0x0000000140AE1590
bool sub_0000000140AE1590(sub_0000000140AE1590_Mask* pMask, int nValue)
{
    return (pMask->nBits & sub_0000000141434710(nValue, pMask->nKey)) != 0;
}
