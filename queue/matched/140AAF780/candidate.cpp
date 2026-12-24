struct Files_140AFB8B0
{
    unsigned char sub_0000000140AFB8B0(unsigned long long nId, unsigned int* pTransferred);   // 0x0000000140AFB8B0
};
extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88

struct sub_0000000140AAF780_Callback
{
    void (*pfnDone)(int nResult, void* pContext);
    void* pContext;
};


// 0x0000000140AAF780
void sub_0000000140AAF780(sub_0000000140AAF780_Callback* pCallback, void* pUnused, void* pKey)
{
    int nExtra = 0;
    struct { int v; } nResultHeld;   // non-original: a one-member struct decides the register
    nResultHeld.v = ((Files_140AFB8B0*)g_0000000141CFBE88)->sub_0000000140AFB8B0((unsigned long long)pKey, (unsigned int*)&nExtra) != 0;
    if (pCallback && pCallback->pfnDone)
        pCallback->pfnDone(nResultHeld.v + 1, pCallback->pContext);
}
