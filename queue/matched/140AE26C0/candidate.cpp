int sub_0000000141434710(int nValue, int nIndex);   // 0x0000000141434710

extern const int g_0000000141686E88[10];   // 0x0000000141686E88

// 0x0000000140AE26C0
int sub_0000000140AE26C0(void* pThis, int nValue)
{
    unsigned int nIndex = (sub_0000000141434710(nValue, 2) >> 5) & 0x1F;
    if (nIndex < 10)
        return g_0000000141686E88[nIndex];
    return 0;
}
