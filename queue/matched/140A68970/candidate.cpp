struct Handler_140A67A40;
struct HandlerOps_140A67A40
{
    char pUnused00[0x90];
    int (*pfnHandle)(Handler_140A67A40* pHandler, int nValue);
};
struct Handler_140A67A40
{
    HandlerOps_140A67A40* pOps;
};
Handler_140A67A40* sub_0000000140A8EA40(int nIndex, int* pError);   // 0x0000000140A8EA40

// Messages 0x100C to 0x100F go to their handler; 1 for any other message, 2 when the handler lookup fails.
// 0x0000000140A68970
int sub_0000000140A68970(void* pContext, int nValue, int nMessage)
{
    unsigned int nIndex = nMessage - 0x100A;
    if (nIndex - 2 <= 3)
    {
        int nError = 0;
        Handler_140A67A40* pHandler = sub_0000000140A8EA40(nIndex, &nError);
        if (nError <= 0)
        {
            int (*pfnHandle)(Handler_140A67A40*, int) = pHandler->pOps->pfnHandle;
            return pfnHandle(pHandler, nValue);
        }
        return 2;
    }
    return 1;
}
