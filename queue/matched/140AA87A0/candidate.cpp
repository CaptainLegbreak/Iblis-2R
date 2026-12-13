unsigned int sub_0000000140A9A010(void* pThis);   // 0x0000000140A9A010

static inline int VarintSize(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}
// 0x0000000140AA87A0
int sub_0000000140AA87A0(void* pThis)
{
    unsigned int n = sub_0000000140A9A010(pThis);
    if (n < 0x80) return n + 1;
    return n + VarintSize(n);
}
