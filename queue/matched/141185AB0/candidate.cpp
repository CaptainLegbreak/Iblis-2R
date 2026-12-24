typedef void (*sub_0000000141185AB0_Fn)(int nContext, void* pArg);

struct sub_0000000141185AB0_Callback
{
    void* pReserved;
    sub_0000000141185AB0_Fn pfnInvoke;
    int nReserved;
    int nContext;
};

// 0x0000000141185AB0
void sub_0000000141185AB0(sub_0000000141185AB0_Callback* pCallback, void** ppArg)
{ sub_0000000141185AB0_Callback* k_pCallback = pCallback;
    sub_0000000141185AB0_Fn& pfnInvoke = *(sub_0000000141185AB0_Fn*)&pCallback; pfnInvoke = k_pCallback->pfnInvoke;
    int nContext = k_pCallback->nContext;
    void* pArg = *ppArg;
    pfnInvoke(nContext, pArg);
}
