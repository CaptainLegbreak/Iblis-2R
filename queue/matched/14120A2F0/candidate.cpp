typedef void (*sub_000000014120A2F0_Fn)(int nContext, void* pArg);

struct sub_000000014120A2F0_Callback
{
    void* pReserved;
    sub_000000014120A2F0_Fn pfnInvoke;
    int nReserved;
    int nContext;
};

// 0x000000014120A2F0
void sub_000000014120A2F0(sub_000000014120A2F0_Callback* pCallback, void** ppArg)
{ sub_000000014120A2F0_Callback* k_pCallback = pCallback;
    sub_000000014120A2F0_Fn& pfnInvoke = *(sub_000000014120A2F0_Fn*)&pCallback; pfnInvoke = k_pCallback->pfnInvoke;
    int nContext = k_pCallback->nContext;
    void* pArg = *ppArg;
    pfnInvoke(nContext, pArg);
}
