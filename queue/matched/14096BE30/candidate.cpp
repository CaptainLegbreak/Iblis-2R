extern const unsigned short g_000000014157CE40[0x100];   // 0x000000014157CE40

// 0x000000014096BE30
unsigned short sub_000000014096BE30(unsigned int nIndex)
{
    if (nIndex < 0x100)
        return g_000000014157CE40[nIndex];
    return 0;
}
