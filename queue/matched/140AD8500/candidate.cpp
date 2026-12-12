struct D2Callback140AD8500Strc
{
    void* pContext;                     // 0x00
    void (*pfnCallback)(void* pContext); // 0x08
};

// 0x0000000140AD8500
bool sub_0000000140AD8500(D2Callback140AD8500Strc* pCallback)
{
    pCallback->pfnCallback(pCallback->pContext);
    return true;
}
