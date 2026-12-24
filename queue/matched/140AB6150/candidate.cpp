struct sub_140AB6150_Callback
{
    void* pUnk0;
    void (*pfnCallback)(void* pContext, void* pData, void* pUnk, void* pUnk2, bool bUnk, void* pUnk3, int nUnk);
    void* pContext;
};

// 0x0000000140AB6150
void sub_0000000140AB6150(sub_140AB6150_Callback* pCallback, void* pData)
{
    if (pData)
    {
        pCallback->pfnCallback(pCallback->pContext, pData, nullptr, nullptr, true, nullptr, 0);
    }
}
