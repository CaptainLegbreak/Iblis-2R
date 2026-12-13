struct Handler_140AE17D0;

struct HandlerOps_140AE17D0
{
    void* apfnSlots[14];
    bool (*pfnAccepts)(Handler_140AE17D0* pHandler, int nValue);
};

struct Handler_140AE17D0
{
    HandlerOps_140AE17D0* pOps;
};

Handler_140AE17D0* sub_0000000140B087D0(int nIndex, int* pError);   // 0x0000000140B087D0

// 0x0000000140AE17D0
bool sub_0000000140AE17D0(void* pContext, int nValue, int nCode)
{
    int nError = 0;
    Handler_140AE17D0* pHandler = sub_0000000140B087D0(nCode - 0x23, &nError);
    if (nError > 0)
        return false;
    bool (*pfnAccepts)(Handler_140AE17D0*, int) = pHandler->pOps->pfnAccepts;
    if (pfnAccepts(pHandler, nValue))
        return true;
    return false;
}
