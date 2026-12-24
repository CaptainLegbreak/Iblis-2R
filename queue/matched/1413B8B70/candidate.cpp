struct String_1413B8B70
{
    union { char szBuf[16]; char* pPtr; };
    unsigned long long nSize;
    unsigned long long nCapacity;
};
void sub_00000001413B8C90(void* pThis, const char* pData, unsigned long long nSize);   // 0x00000001413B8C90

// 0x00000001413B8B70
void sub_00000001413B8B70(void* pThis, const String_1413B8B70* pString)
{
    unsigned long long nSize = pString->nSize;
    const char* pData = pString->szBuf;
    if (pString->nCapacity >= 16)
        pData = pString->pPtr;
    sub_00000001413B8C90(pThis, pData, nSize);
}
