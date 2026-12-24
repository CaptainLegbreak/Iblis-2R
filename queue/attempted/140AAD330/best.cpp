// 0x0000000140AAD330  bzip2-compresses a buffer; a full output buffer stores the input size as the output size and fails softly, any other error is reported as "bzip2Compress:%d"

int sub_0000000140B653E0(void* pDest, unsigned int* pnDestSize, const void* pSource, unsigned int nSourceSize);   // 0x0000000140B653E0
int sub_0000000140B57420(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...);   // 0x0000000140B57420
void sub_0000000140B58AC0(unsigned int nError, const char* pszFile, int nLine, const char* pszMessage);   // 0x0000000140B58AC0

// 0x0000000140AAD330
int sub_0000000140AAD330(void* pDest, unsigned int* pnDestSize, const void* pSource, unsigned int nSourceSize, int* pnError)
{
    int nResult = sub_0000000140B653E0(pDest, pnDestSize, pSource, nSourceSize);
    if (nResult == -8)
    {
        *pnDestSize = nSourceSize;
        nResult = 0;
    }
    else if (nResult)
    {
        char szMessage[0x100];
        sub_0000000140B57420(szMessage, sizeof(szMessage), "bzip2Compress:%d", nResult);
        sub_0000000140B58AC0(0x85100083, "<unknown>", 0, szMessage);
        return 0;
    }
    else
    {
        nResult = 1;
    }
    *pnError = 0;
    return nResult;
}
