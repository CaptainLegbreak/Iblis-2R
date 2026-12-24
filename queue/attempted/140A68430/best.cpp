struct sub_0000000140A68430_Field { int nKey; int nMask; int nShift; };
int sub_00000001413A58E0(int nValue, int nKey);   // 0x00000001413A58E0

// 0x0000000140A68430
int sub_0000000140A68430(sub_0000000140A68430_Field* pField, int nValue)
{
    return (sub_00000001413A58E0(nValue, pField->nKey) & pField->nMask) >> pField->nShift;
}
