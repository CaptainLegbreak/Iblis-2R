struct Table140B8C3A0
{
    void* apUnused[4];                  // +0x00
    int (*pfnFallback)();               // +0x20
    void* apUnused28[9];                // +0x28
    int (*pfnFallback70)(void*, int);   // +0x70
    void (*pfnFallback78)(void*, void*, int);   // +0x78
};

int sub_0000000140B12790();   // 0x0000000140B12790
extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348

// 0x0000000140B12560
void sub_0000000140B12560(void* pContext, void* pData, int nValue)
{
    if (!sub_0000000140B12790())
        g_00000001418A9348->pfnFallback78(pContext, pData, nValue);
}
