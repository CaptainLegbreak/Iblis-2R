#!/bin/bash
VA=$1; CAL=$2
cat <<CPP
int sub_$CAL(void* pContext, long long nIndex, void* pArg3, void* pArg4, void* pArg5, long long nValue, int nStride, int* pValue, void* pUnk1, void* pUnk2);   // 0x$CAL

// 0x$VA
int sub_$VA(void* pContext, int nIndex, void* pArg3, void* pArg4, void* pArg5, int nValue, int* pOut)
{
    int nResult = sub_$CAL(pContext, nIndex, pArg3, pArg4, pArg5, nValue, 8, &nValue, nullptr, nullptr);
    *pOut = nValue;
    return nValue - ((nResult * nResult) >> 6);
}
CPP
