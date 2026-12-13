// Invokes a bound callback (context at +0x60, function at +0x68) when either half is set; always succeeds.

struct sub_0000000140EF3FD0_Callback
{
    char _unk0x00[0x60];
    void* pContext;                                  // +0x60
    void (*pfnCall)(void* pContext);                 // +0x68
};

// 0x0000000140EF3FD0
bool sub_0000000140EF3FD0(sub_0000000140EF3FD0_Callback* pCallback)
{
    if (pCallback->pContext || pCallback->pfnCall)
        pCallback->pfnCall(pCallback->pContext);
    return true;
}
