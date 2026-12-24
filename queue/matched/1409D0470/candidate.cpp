void sub_00000001409C9660(void* pThis, void* pOut, void* pData, bool bFlag);   // 0x00000001409C9660

// 0x00000001409D0470
void* sub_00000001409D0470(char* pThis, void* pOut)
{
    sub_00000001409C9660(pThis, pOut, pThis + 0x38, ((*(unsigned int*)(pThis + 0x274) >> 2) & 1) != 0);
    return pOut;
}
