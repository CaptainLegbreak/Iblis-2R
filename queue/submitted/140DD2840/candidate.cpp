struct D2UnknownStrc
{
    char unk0x000[0x1AC];
    volatile unsigned int nFlags;           // 0x1AC
};

int sub_0000000140DA84D0(D2UnknownStrc* pThis, void* pArg, int nValue);   // 0x0000000140DA84D0

// 0x0000000140DD2840
int sub_0000000140DD2840(D2UnknownStrc* pThis, void* pArg, char nValue)
{
    if (pThis->nFlags & 1)
        return sub_0000000140DA84D0(pThis, pArg, nValue);
    return -1;
}
