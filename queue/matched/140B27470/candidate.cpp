// Converts the int in place with sub_0000000140B267E0 (mode 1) and reports success.
int sub_0000000140B267E0(void* pContext, int nValue, void* pArg2, void* pArg3, int nMode);   // 0x0000000140B267E0

// 0x0000000140B27470
int sub_0000000140B27470(void* pContext, int* pValue, void* pArg2, void* pArg3)
{
    *pValue = sub_0000000140B267E0(pContext, *pValue, pArg2, pArg3, 1);
    return 1;
}
