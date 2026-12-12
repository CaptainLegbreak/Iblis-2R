// Formats into a bounded buffer and always terminates it: at the returned length when it fits, else at the start.
unsigned long long sub_0000000140BCA410(char* pBuffer, unsigned long long nSize, int nValue, void* pArg); // 0x0000000140BCA410

// 0x0000000140BCE010
void sub_0000000140BCE010(char* pBuffer, unsigned long long nSize, const int* pValue, void* pArg)
{
    unsigned long long nLength = sub_0000000140BCA410(pBuffer, nSize, *pValue, pArg);
    if (nSize)
        pBuffer[nLength < nSize ? nLength : 0] = 0;
}
