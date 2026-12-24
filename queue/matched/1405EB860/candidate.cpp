void sub_00000001405E9D20(void* pData, void* pArg, int nValue);   // 0x00000001405E9D20

// 0x00000001405EB860
void sub_00000001405EB860(char* pThis, void* pArg, int* pValue)
{
    sub_00000001405E9D20(*(void**)(pThis + 8), pArg, *pValue);
}
