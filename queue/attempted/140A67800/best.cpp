struct sub_0000000140A67800_Mask { int nKey; int nBits; };
int sub_00000001413A58E0(int nValue, int nKey);   // 0x00000001413A58E0

// 0x0000000140A67800
bool sub_0000000140A67800(sub_0000000140A67800_Mask* pMask, int nValue)
{
    return (pMask->nBits & sub_00000001413A58E0(nValue, pMask->nKey)) != 0;
}
