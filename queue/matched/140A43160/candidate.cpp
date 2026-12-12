void sub_0000000140A3C350(void* pThis, void* pOut, void* pData, bool bFlag);   // 0x0000000140A3C350

// 0x0000000140A43160
void* sub_0000000140A43160(char* pThis, void* pOut)
{
    sub_0000000140A3C350(pThis, pOut, pThis + 0x38, ((*(unsigned int*)(pThis + 0x274) >> 2) & 1) != 0);
    return pOut;
}
