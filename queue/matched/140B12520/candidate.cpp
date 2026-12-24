struct Table140B8C3A0
{
    void* apUnused[4];                  // +0x00
    int (*pfnFallback)();               // +0x20
    void* apUnused28[9];                // +0x28
    int (*pfnFallback70)(void*, int);   // +0x70
};

int sub_0000000140B12790();   // 0x0000000140B12790
extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348

// 0x0000000140B12520
int sub_0000000140B12520(void* pContext, int nValue)
{
    if (sub_0000000140B12790())
        return 0;
    return g_00000001418A9348->pfnFallback70(pContext, nValue);
}
