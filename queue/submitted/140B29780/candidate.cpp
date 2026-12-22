bool sub_0000000140B75820(void* pTable, void* pKey, int* pExtra);   // 0x0000000140B75820
extern void* g_0000000141DEB0B8;   // 0x0000000141DEB0B8

struct sub_0000000140B29780_Callback
{
    void (*pfnDone)(int nResult, void* pContext);
    void* pContext;
};


// 0x0000000140B29780
void sub_0000000140B29780(sub_0000000140B29780_Callback* pCallback, void* pUnused, void* pKey)
{
    int nExtra = 0;
    struct { int v; } nResultHeld;   // non-original: a one-member struct decides the register
    nResultHeld.v = sub_0000000140B75820(g_0000000141DEB0B8, pKey, &nExtra) != 0;
    if (pCallback && pCallback->pfnDone)
        pCallback->pfnDone(nResultHeld.v + 1, pCallback->pContext);
}
