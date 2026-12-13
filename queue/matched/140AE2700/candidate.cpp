struct Handler_140AE17D0;
struct HandlerOps_140AE17D0
{
    char pUnused00[0x90];
    int (*pfnHandle)(Handler_140AE17D0* pHandler, int nValue);
};
struct Handler_140AE17D0
{
    HandlerOps_140AE17D0* pOps;
};
Handler_140AE17D0* sub_0000000140B087D0(int nIndex, int* pError);   // 0x0000000140B087D0

// Messages 0x100C to 0x100F go to their handler; 1 for any other message, 2 when the handler lookup fails.
// 0x0000000140AE2700
int sub_0000000140AE2700(void* pContext, int nValue, int nMessage)
{
    unsigned int nIndex = nMessage - 0x100A;
    if (nIndex - 2 <= 3)
    {
        int nError = 0;
        Handler_140AE17D0* pHandler = sub_0000000140B087D0(nIndex, &nError);
        if (nError <= 0)
        {
            int (*pfnHandle)(Handler_140AE17D0*, int) = pHandler->pOps->pfnHandle;
            return pfnHandle(pHandler, nValue);
        }
        return 2;
    }
    return 1;
}
