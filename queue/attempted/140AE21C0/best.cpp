struct sub_0000000140AE21C0_Field { int nKey; int nMask; int nShift; };
int sub_0000000141434710(int nValue, int nKey);   // 0x0000000141434710

// 0x0000000140AE21C0
int sub_0000000140AE21C0(sub_0000000140AE21C0_Field* pField, int nValue)
{
    return (sub_0000000141434710(nValue, pField->nKey) & pField->nMask) >> pField->nShift;
}
