#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B75F70(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// Logs an async I/O error on the "aio" channel with the system's text for the error code (a few common codes have
// fixed texts).
// 0x0000000140B75F70
void sub_0000000140B75F70(unsigned int nError, const char* szWhat)
{
    char szMessage[0x400];
    if (nError == 0)
        CopyLiteral_140B75F70(szMessage, "Success");
    else if (nError == 122)
        CopyLiteral_140B75F70(szMessage, "Result too large");
    else if (nError == 87)
        CopyLiteral_140B75F70(szMessage, "Invalid argument");
    else if (nError == 1)
        CopyLiteral_140B75F70(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, sizeof(szMessage), nError);
    sub_0000000140BD1C10("aio", 4, "<>", 0, "%s Error (%u): %s", szWhat, nError, szMessage);
}
