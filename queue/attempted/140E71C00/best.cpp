int sub_0000000140027670(void* pContext, long long nIndex, void* pArg3, void* pArg4, void* pArg5, long long nValue, int nStride, int* pValue, void* pUnk1, void* pUnk2);   // 0x0000000140027670

// 0x0000000140E71C00
int sub_0000000140E71C00(void* pContext, int nIndex, void* pArg3, void* pArg4, void* pArg5, int nValue, int* pOut)
{
    int nResult = sub_0000000140027670(pContext, nIndex, pArg3, pArg4, pArg5, nValue, 8, &nValue, nullptr, nullptr);
    *pOut = nValue;
    return nValue - ((nResult * nResult) >> 6);
}
