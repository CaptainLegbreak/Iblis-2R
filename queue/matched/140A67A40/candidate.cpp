struct Handler_140A67A40;

struct HandlerOps_140A67A40
{
    void* apfnSlots[14];
    bool (*pfnAccepts)(Handler_140A67A40* pHandler, int nValue);
};

struct Handler_140A67A40
{
    HandlerOps_140A67A40* pOps;
};

Handler_140A67A40* sub_0000000140A8EA40(int nIndex, int* pError);   // 0x0000000140A8EA40

// 0x0000000140A67A40
bool sub_0000000140A67A40(void* pContext, int nValue, int nCode)
{
    int nError = 0;
    Handler_140A67A40* pHandler = sub_0000000140A8EA40(nCode - 0x23, &nError);
    if (nError > 0)
        return false;
    bool (*pfnAccepts)(Handler_140A67A40*, int) = pHandler->pOps->pfnAccepts;
    if (pfnAccepts(pHandler, nValue))
        return true;
    return false;
}
