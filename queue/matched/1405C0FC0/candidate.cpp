void sub_00000001405677C0(void* pData, void* pArg, int nValue);   // 0x00000001405677C0

// 0x00000001405C0FC0
void sub_00000001405C0FC0(char* pThis, void* pArg, int* pValue)
{
    sub_00000001405677C0(pThis + 8, pArg, *pValue);
}
