void sub_0000000140651640(void* pData, void* pArg, int nValue);   // 0x0000000140651640

// 0x0000000140652AB0
void sub_0000000140652AB0(char* pThis, void* pArg, int* pValue)
{
    sub_0000000140651640(*(void**)(pThis + 8), pArg, *pValue);
}
