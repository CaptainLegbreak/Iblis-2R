struct sub_0000000140B46900_VTable
{
    bool (*pfnHandle)(void* pThis, void* pOwner, void* pValue, int nValue);
};
struct sub_0000000140B46900_Handler { sub_0000000140B46900_VTable* pVTable; };
struct sub_0000000140B46900_Owner
{
    char pad[0x40];
    sub_0000000140B46900_Handler* pHandler;
};

// 0x0000000140B46900
bool sub_0000000140B46900(sub_0000000140B46900_Owner* pOwner, void* pValue, int nValue)
{
    sub_0000000140B46900_Handler* pHandler = pOwner->pHandler;
    if (pHandler)
        return pHandler->pVTable->pfnHandle(pHandler, pOwner, pValue, nValue);
    return false;
}
