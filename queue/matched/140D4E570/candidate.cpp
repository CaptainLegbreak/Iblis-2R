struct D2UnknownStrc
{
    char unk0x000[0x1AC];
    volatile unsigned int nFlags;           // 0x1AC
};

int sub_0000000140D24200(D2UnknownStrc* pThis, void* pArg, int nValue);   // 0x0000000140D24200

// 0x0000000140D4E570
int sub_0000000140D4E570(D2UnknownStrc* pThis, void* pArg, char nValue)
{
    if (pThis->nFlags & 1)
        return sub_0000000140D24200(pThis, pArg, nValue);
    return -1;
}
