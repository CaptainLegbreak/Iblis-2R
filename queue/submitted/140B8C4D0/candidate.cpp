struct Table140B8C3A0
{
    void* apUnused[4];                  // +0x00
    int (*pfnFallback)();               // +0x20
    void* apUnused28[9];                // +0x28
    int (*pfnFallback70)(void*, int);   // +0x70
    void (*pfnFallback78)(void*, void*, int);   // +0x78
};

int sub_0000000140B8C700();   // 0x0000000140B8C700
extern Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608

// 0x0000000140B8C4D0
void sub_0000000140B8C4D0(void* pContext, void* pData, int nValue)
{
    if (!sub_0000000140B8C700())
        g_0000000141998608->pfnFallback78(pContext, pData, nValue);
}
