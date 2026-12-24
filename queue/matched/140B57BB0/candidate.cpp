// Writes a line to a file handle with every bare LF turned into CRLF, starting the buffer with CRLF and
// ending it with CRLF when the text does not already end in LF. The buffer lives on the stack (_alloca).
#include <malloc.h>
#include <string.h>

typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;

extern "C" __declspec(dllimport) BOOL __stdcall WriteFile(HANDLE hFile, const void* lpBuffer, DWORD nNumberOfBytesToWrite, DWORD* lpNumberOfBytesWritten, void* lpOverlapped);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();

struct FileOutput_140B57BB0
{
    HANDLE hFile;
};

// 0x0000000140B57BB0
void sub_0000000140B57BB0(FileOutput_140B57BB0* pOutput, const char* szText)
{
    const size_t nLength = strlen(szText);
    char* pBuffer = (char*)_alloca(nLength * 2 + 4);
    size_t i = 0;
    char nPrevious = 0;

    pBuffer[0] = '\r';
    pBuffer[1] = '\n';
    unsigned int nOut = 2;

    for (; i < nLength; ++i)
    {
        const char c = szText[i];
        if (c == '\n' && nPrevious != '\r')
            pBuffer[nOut++] = '\r';
        pBuffer[nOut++] = c;
        nPrevious = c;
    }

    if (nPrevious != '\n')
    {
        pBuffer[nOut++] = '\r';
        pBuffer[nOut++] = '\n';
    }
    pBuffer[nOut] = '\0';

    DWORD nWritten;
    if (!WriteFile(pOutput->hFile, pBuffer, nOut, &nWritten, nullptr))
        GetLastError();
}
