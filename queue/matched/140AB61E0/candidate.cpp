struct D2Callback140AB61E0Strc
{
    void* p0;                           // 0x00
    void (*pfnCallback)(void* pContext, void* pValue, void* p3, void* p4, bool b5, void* p6, int n7);   // 0x08
    void* pContext;                     // 0x10
};

// 0x0000000140AB61E0
void sub_0000000140AB61E0(D2Callback140AB61E0Strc* pCallback, void* pValue)
{
    if (pValue)
    {
        pCallback->pfnCallback(pCallback->pContext, pValue, nullptr, nullptr, false, nullptr, 0);
    }
}
