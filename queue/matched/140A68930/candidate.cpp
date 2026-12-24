int sub_00000001413A58E0(int nValue, int nIndex);   // 0x00000001413A58E0

extern const int g_000000014159B808[10];   // 0x000000014159B808

// 0x0000000140A68930
int sub_0000000140A68930(void* pThis, int nValue)
{
    unsigned int nIndex = (sub_00000001413A58E0(nValue, 2) >> 5) & 0x1F;
    if (nIndex < 10)
        return g_000000014159B808[nIndex];
    return 0;
}
