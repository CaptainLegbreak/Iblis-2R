struct D2PropertyRange { char unknown[8]; int nMinimum; int nMaximum; };
int sub_0000000140283810(void* pItem, int nMinimum, int nMaximum); // 0x0000000140283810
int sub_0000000140284430(unsigned char nVersion, int nOperation, void* pOwner, void* pItem, int nValue, int nStat, int nFlag, int nUnused, int nArg8, int nArg9); // 0x0000000140284430
// 0x00000001402863A0
int sub_00000001402863A0(unsigned char nVersion, int nOperation, void* pOwner, void* pItem, D2PropertyRange* pProperty, int nStat, int nFlag, int nArg8, int nArg9)
{
    int nValue = sub_0000000140283810(pItem, pProperty->nMinimum, pProperty->nMaximum);
    return sub_0000000140284430(nVersion, nOperation, pOwner, pItem, nValue, nStat, nFlag, 0, nArg8, nArg9);
}
