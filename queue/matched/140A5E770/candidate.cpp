struct D2Callback140A5E770Strc
{
    void* pContext;                     // 0x00
    void (*pfnCallback)(void* pContext); // 0x08
};

// 0x0000000140A5E770
bool sub_0000000140A5E770(D2Callback140A5E770Strc* pCallback)
{
    pCallback->pfnCallback(pCallback->pContext);
    return true;
}
