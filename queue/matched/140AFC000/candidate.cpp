#include <string.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140AFC000(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// Logs an async I/O error on the "aio" channel with the system's text for the error code (a few common codes have
// fixed texts).
// 0x0000000140AFC000
void sub_0000000140AFC000(unsigned int nError, const char* szWhat)
{
    char szMessage[0x400];
    if (nError == 0)
        CopyLiteral_140AFC000(szMessage, "Success");
    else if (nError == 122)
        CopyLiteral_140AFC000(szMessage, "Result too large");
    else if (nError == 87)
        CopyLiteral_140AFC000(szMessage, "Invalid argument");
    else if (nError == 1)
        CopyLiteral_140AFC000(szMessage, "Operation not supported");
    else
        sub_0000000140B543B0(szMessage, sizeof(szMessage), nError);
    sub_0000000140B57020("aio", 4, "<>", 0, "%s Error (%u): %s", szWhat, nError, szMessage);
}
