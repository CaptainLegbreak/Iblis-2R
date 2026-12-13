struct Table140B8C3A0
{
    void* apUnused[4];                  // +0x00
    int (*pfnFallback)();               // +0x20
    void* apUnused28[9];                // +0x28
    int (*pfnFallback70)(void*, int);   // +0x70
};

int sub_0000000140B8C700();   // 0x0000000140B8C700
extern Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608

// 0x0000000140B8C490
int sub_0000000140B8C490(void* pContext, int nValue)
{
    if (sub_0000000140B8C700())
        return 0;
    return g_0000000141998608->pfnFallback70(pContext, nValue);
}
