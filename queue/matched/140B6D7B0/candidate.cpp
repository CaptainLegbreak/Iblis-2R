#include <string.h>

struct Overlapped_140B6D7B0
{
    unsigned long long nInternal;
    unsigned long long nInternalHigh;
    unsigned int nOffset;
    unsigned int nOffsetHigh;
    void* hEvent;
};
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytesToWrite, unsigned int* pBytesWritten, Overlapped_140B6D7B0* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B6D7B0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B6D7B0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B6D7B0(char* szMessage, unsigned long long nSize, const SystemError_140B6D7B0& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B6D7B0(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B6D7B0(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B6D7B0(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B6D7B0(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in ebx with the zero byte of "Success" taken from edi

// The library's result code for a system error.
inline int ResultFromError_140B6D7B0(const SystemError_140B6D7B0& tError)
{
    switch (tError.nCode)
    {
    case 0:
        return 0;
    case 5:
        return 20;
    case 112:
        return 7;
    default:
        return 8;
    }
}

// Writes at an offset; the number of bytes written comes back through pWritten.
inline SystemError_140B6D7B0 WriteAt_140B6D7B0(void* hFile, const void* pData, unsigned int nSize, unsigned long long nOffset, unsigned int* pWritten)
{
    unsigned int nWritten;
    Overlapped_140B6D7B0 tOverlapped = {};
    tOverlapped.nOffset = (unsigned int)nOffset;
    tOverlapped.nOffsetHigh = (unsigned int)(nOffset >> 32);
    if (!WriteFile(hFile, pData, nSize, &nWritten, &tOverlapped))
    {
        *pWritten = 0;
        const SystemError_140B6D7B0 tError = { GetLastError() };
        return tError;
    }
    *pWritten = nWritten;
    return (*(const SystemError_140B6D7B0*)&g_000000014165C98C);
}

// Writes a block of a table file.
// 0x0000000140B6D7B0
int sub_0000000140B6D7B0(void** pFile, const char* szName, const void* pData, unsigned int nSize, unsigned long long nOffset)
{
    unsigned int nWritten;
    const SystemError_140B6D7B0 tError = WriteAt_140B6D7B0(*pFile, pData, nSize, nOffset, &nWritten);
    if (tError.nCode == 0 && nWritten == nSize)
        return 0;
    char szMessage[0x100];
    ErrorText_140B6D7B0(szMessage, sizeof(szMessage), tError);
    sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to write '%s' to table file. Error (%u): %s", szName, tError.nCode, szMessage);
    return ResultFromError_140B6D7B0(tError);
}
