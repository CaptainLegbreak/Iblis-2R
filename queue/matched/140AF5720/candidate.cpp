// iblis: std:c++17
#include <string.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140AF5720
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140AF5720(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140AF5720(char* szMessage, unsigned long long nSize, const SystemError_140AF5720& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140AF5720(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140AF5720(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140AF5720(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140AF5720(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

struct Overlapped_140AF5720
{
    unsigned long long nInternal;
    unsigned long long nInternalHigh;
    unsigned int nOffset;
    unsigned int nOffsetHigh;
    void* hEvent;
};
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, Overlapped_140AF5720* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

extern const int g_000000014157AB8C;   // 0x000000014157AB8C

struct File_140AF5720
{
    void* hFile;

    // Reads at an offset; reading past the end isn't an error. The number of bytes read comes back through pRead.
    SystemError_140AF5720 ReadAt(unsigned long long nOffset, void* pData, unsigned int nSize, unsigned int* pRead) const
    {
        unsigned int nRead;
        Overlapped_140AF5720 tOverlapped = {};
        tOverlapped.nOffset = (unsigned int)nOffset;
        tOverlapped.nOffsetHigh = (unsigned int)(nOffset >> 32);
        if (!ReadFile(hFile, pData, nSize, &nRead, &tOverlapped) && GetLastError() != 38)
        {
            *pRead = 0;
            const SystemError_140AF5720 tError = { GetLastError() };
            return tError;
        }
        *pRead = nRead;
        return (*(const SystemError_140AF5720*)&g_000000014157AB8C);
    }
};

// The library's result code for a system error.
inline int ResultFromError_140AF5720(const SystemError_140AF5720& tError)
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

struct Allocator_140AF5720
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct KeyTable_140AF5720
{
    Allocator_140AF5720* pAllocator;    // 0x00
    char pad_0008[0x40];
    void* pData;                        // 0x48
    unsigned int nSize;                 // 0x50
};

// The captures of the lambda that reads the whole table.
struct ReadTable_140AF5720
{
    KeyTable_140AF5720* pTable;         // 0x00
    unsigned long long* pSize;          // 0x08
    File_140AF5720* pFile;              // 0x10
};

// Reads the whole key mapping table into memory.
// 0x0000000140AF5720
int sub_0000000140AF5720(ReadTable_140AF5720* pThis)
{
    pThis->pTable->nSize = (unsigned int)*pThis->pSize;
    pThis->pTable->pData = pThis->pTable->pAllocator->Allocate(pThis->pTable->nSize, 16);
    unsigned int nRead;
    const SystemError_140AF5720 tError = pThis->pFile->ReadAt(0, pThis->pTable->pData, pThis->pTable->nSize, &nRead);
    if (tError.nCode == 0 && nRead == pThis->pTable->nSize)
        return 0;
    char szMessage[0x100];
    ErrorText_140AF5720(szMessage, sizeof(szMessage), tError);
    sub_0000000140B57020("casc", 4, "<>", 0, "Failed to read KMT file data. Error (%u): %s", tError.nCode, szMessage);
    const int nResult = ResultFromError_140AF5720(tError);
    return nResult;
}
