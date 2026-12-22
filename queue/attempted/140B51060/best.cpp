#include <string.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B51060
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B51060(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B51060(char* szMessage, unsigned long long nSize, const SystemError_140B51060& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B51060(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B51060(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B51060(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B51060(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct Overlapped_140B51060
{
    unsigned long long nInternal;
    unsigned long long nInternalHigh;
    unsigned int nOffset;
    unsigned int nOffsetHigh;
    void* hEvent;
};
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, Overlapped_140B51060* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

extern const SystemError_140B51060 g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in ebx beside the bytes read

struct File_140B51060
{
    void* hFile;

    // Reads at an offset; reading past the end isn't an error. The number of bytes read comes back through pRead.
    SystemError_140B51060 ReadAt(unsigned long long nOffset, void* pData, unsigned int nSize, unsigned int* pRead) const
    {
        unsigned int nRead;
        Overlapped_140B51060 tOverlapped = {};
        tOverlapped.nOffset = (unsigned int)nOffset;
        tOverlapped.nOffsetHigh = (unsigned int)(nOffset >> 32);
        if (!ReadFile(hFile, pData, nSize, &nRead, &tOverlapped) && GetLastError() != 38)
        {
            *pRead = 0;
            const SystemError_140B51060 tError = { GetLastError() };
            return tError;
        }
        *pRead = nRead;
        return g_000000014165C98C;
    }
};
SystemError_140B51060 sub_0000000140BC66E0(void* pFile, const char* szPath, int nMode, int nFlags);   // 0x0000000140BC66E0

struct OpenFile_140B51060 : File_140B51060
{
    OpenFile_140B51060(void* h) { hFile = h; }
    OpenFile_140B51060() { hFile = (void*)-1; }
    ~OpenFile_140B51060()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
    SystemError_140B51060 Open(const char* szPath, int nMode)
    {
        OpenFile_140B51060 tFile;
        const SystemError_140B51060 tError = sub_0000000140BC66E0(&tFile, szPath, nMode, 0);
        hFile = tFile.hFile; tFile.hFile = (void*)-1;
        return tError;
    }
    long long Size() const
    {
        long long nSize;
        if (!GetFileSizeEx(hFile, &nSize)) return 0; return nSize;
    }
};

struct ByteArray_140B51060
{
    void* pAllocator;                   // 0x00
    unsigned char* pData;               // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};
void sub_0000000140B24F90(ByteArray_140B51060* pArray, unsigned int nSize);   // 0x0000000140B24F90

// Reads a whole config file into a byte array.
// 0x0000000140B51060
unsigned char sub_0000000140B51060(const char* szPath, ByteArray_140B51060* pData)
{
    if (!szPath || !*szPath)
        return 3;
    void* hOpened = (void*)-1;
    const SystemError_140B51060 tOpened = sub_0000000140BC66E0(&hOpened, szPath, 2, 0);
    OpenFile_140B51060 tFile(hOpened);
    if (tOpened.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B51060(szMessage, sizeof(szMessage), tOpened);
        return 1;
    }
    unsigned int nSize; { unsigned long long nWide = tFile.Size(); nSize = (unsigned int)nWide; }
    if (nSize == 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read config file. Config file is zero bytes.");
        return 1;
    }
    sub_0000000140B24F90(pData, (unsigned int)nSize);
    unsigned int nRead;
    const SystemError_140B51060 tError = tFile.ReadAt(0, pData->pData, (unsigned int)nSize, &nRead);
    if (tError.nCode != 0 || nRead != (unsigned int)nSize)
    {
        char szMessage[0x100];
        ErrorText_140B51060(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read config file. Error (%u): %s", tError.nCode, szMessage);
        return 1;
    }
    return 0;
}
