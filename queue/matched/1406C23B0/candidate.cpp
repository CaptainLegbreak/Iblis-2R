void sub_00000001406C0F80(void* pData, void* pArg, int nValue);   // 0x00000001406C0F80

// 0x00000001406C23B0
void sub_00000001406C23B0(char* pThis, void* pArg, int* pValue)
{
    sub_00000001406C0F80(*(void**)(pThis + 8), pArg, *pValue);
}
