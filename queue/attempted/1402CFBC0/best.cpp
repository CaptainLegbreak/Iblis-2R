struct D2PropertyRange { char unknown[8]; int nMinimum; int nMaximum; };
int sub_00000001402CD180(void* pItem, int nMinimum, int nMaximum); // 0x00000001402CD180
int sub_00000001402CDC90(unsigned char nVersion, int nOperation, void* pOwner, void* pItem, int nValue, int nStat, int nFlag, int nUnused, int nArg8, int nArg9); // 0x00000001402CDC90
// 0x00000001402CFBC0
int sub_00000001402CFBC0(unsigned char nVersion, int nOperation, void* pOwner, void* pItem, D2PropertyRange* pProperty, int nStat, int nFlag, int nArg8, int nArg9)
{
    int nValue = sub_00000001402CD180(pItem, pProperty->nMinimum, pProperty->nMaximum);
    return sub_00000001402CDC90(nVersion, nOperation, pOwner, pItem, nValue, nStat, nFlag, 0, nArg8, nArg9);
}
