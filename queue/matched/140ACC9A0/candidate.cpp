struct sub_0000000140ACC9A0_VTable
{
    bool (*pfnHandle)(void* pThis, void* pOwner, void* pValue, int nValue);
};
struct sub_0000000140ACC9A0_Handler { sub_0000000140ACC9A0_VTable* pVTable; };
struct sub_0000000140ACC9A0_Owner
{
    char pad[0x40];
    sub_0000000140ACC9A0_Handler* pHandler;
};

// 0x0000000140ACC9A0
bool sub_0000000140ACC9A0(sub_0000000140ACC9A0_Owner* pOwner, void* pValue, int nValue)
{
    sub_0000000140ACC9A0_Handler* pHandler = pOwner->pHandler;
    if (pHandler)
        return pHandler->pVTable->pfnHandle(pHandler, pOwner, pValue, nValue);
    return false;
}
