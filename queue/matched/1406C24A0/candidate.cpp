void sub_00000001406BFAD0(void* pData, void* pArg, int nValue);   // 0x00000001406BFAD0

// 0x00000001406C24A0
void sub_00000001406C24A0(char* pThis, void* pArg, int* pValue)
{
    sub_00000001406BFAD0(*(void**)(pThis + 8), pArg, *pValue);
}
