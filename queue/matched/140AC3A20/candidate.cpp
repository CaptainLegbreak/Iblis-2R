struct Unk140AC3A20
{
    char unk0x00[0x08];
    int nCount;                             // 0x08
    char unk0x0C[0x18 - 0x0C];
    int* pValues;                           // 0x18
};

// 0x0000000140AC3A20
int sub_0000000140AC3A20(Unk140AC3A20* pThis, int nIndex)
{
    if (nIndex >= 0 && pThis->nCount > 0 && pThis->nCount - nIndex > 0)
        return pThis->pValues[nIndex];
    return 0;
}
