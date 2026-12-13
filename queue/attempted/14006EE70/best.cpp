struct Table_14006EE70
{
    unsigned char aData[0x400];             // 0x000
};

extern Table_14006EE70 g_0000000141EBE5F0[];   // 0x0000000141EBE5F0

void sub_000000014006EE20(Table_14006EE70* pTable, unsigned int nLow, unsigned int nValue);   // 0x000000014006EE20

// 0x000000014006EE70
void sub_000000014006EE70(unsigned int nValue, int nIndex)
{
    sub_000000014006EE20(&g_0000000141EBE5F0[nIndex], nValue & 0x7F, nValue);
}
