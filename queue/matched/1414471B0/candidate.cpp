struct String_1414471B0
{
    union { char szBuf[16]; char* pPtr; };
    unsigned long long nSize;
    unsigned long long nCapacity;
};
void sub_00000001414472D0(void* pThis, const char* pData, unsigned long long nSize);   // 0x00000001414472D0

// 0x00000001414471B0
void sub_00000001414471B0(void* pThis, const String_1414471B0* pString)
{
    unsigned long long nSize = pString->nSize;
    const char* pData = pString->szBuf;
    if (pString->nCapacity >= 16)
        pData = pString->pPtr;
    sub_00000001414472D0(pThis, pData, nSize);
}
