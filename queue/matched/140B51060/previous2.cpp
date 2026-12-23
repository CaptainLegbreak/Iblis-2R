// iblis: std:c++17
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

extern const int g_000000014165C98C;   // 0x000000014165C98C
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
        return (*(const SystemError_140B51060*)&g_000000014165C98C);
    }
};
extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int nFlags, const char* szFrom, int nFromSize, wchar_t* wszTo, int nToSize);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* wszPath, unsigned int nAccess, unsigned int nShare, void* pSecurity, unsigned int nDisposition, unsigned int nFlags, void* hTemplate);
extern "C" __declspec(dllimport) unsigned int __stdcall SetFilePointer(void* hFile, int nDistance, int* pDistanceHigh, unsigned int nMethod);


// The kinds of a CreateFileW argument and the UTF-16 path. Being structs decides which registers they get.
struct FileAccess_140B51060 { unsigned int nValue; };
struct Disposition_140B51060 { unsigned int nValue; };
struct WidePath_140B51060 { wchar_t* wszText; };

inline void AddOpenFlags_140B51060(unsigned int nFlags, unsigned int& nAttributes)
{
    if (nFlags & 2)
        nAttributes |= 0x20000000;      // no buffering
    if (nFlags & 4)
        nAttributes |= 0x10000000;      // random access
    else if (nFlags & 8)
        nAttributes |= 0x08000000;      // sequential scan
}

inline void* OpenWide_140B51060(const wchar_t* wszPath, unsigned int nAccess, unsigned int nAttributes, unsigned int nDisposition)
{
    return CreateFileW(wszPath, nAccess, 7, nullptr, nDisposition, nAttributes, nullptr);
}

// Opens a file by its UTF-8 path. nMode: 0 and 6 write, 1 and 7 read and write (made when missing), 2 read, 3 read and
// write (must exist), 4 write, 5 read and write (always made afresh); 6 and 7 append.
// 0x0000000140BC66E0
static __declspec(noinline) SystemError_140B51060 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags)
{
    Disposition_140B51060 tDisposition;
    unsigned int nAttributes = 0x80;
    FileAccess_140B51060 tAccess;
    switch (nMode)
    {
    case 0:
    case 6:
        tAccess.nValue = 0x40000000;
        tDisposition.nValue = 4;
        break;
    case 2:
        tAccess.nValue = 0x80000000;
        tDisposition.nValue = 3;
        break;
    case 3:
        tAccess.nValue = 0xC0000000;
        tDisposition.nValue = 3;
        break;
    case 4:
        tAccess.nValue = 0x40000000;
        tDisposition.nValue = 2;
        break;
    case 5:
        tAccess.nValue = 0xC0000000;
        tDisposition.nValue = 2;
        break;
    case 1:
    case 7:
        tAccess.nValue = 0xC0000000;
        tDisposition.nValue = 4;
        break;
    default:
        return { 87 };
    }
    AddOpenFlags_140B51060(nFlags, nAttributes);
    const WidePath_140B51060 tPath = { (wchar_t*)_alloca((strlen(szPath) + 1) * sizeof(wchar_t)) };
    MultiByteToWideChar(65001, 0, szPath, -1, tPath.wszText, 0x3FFFFFFF);
    void* const hFile = OpenWide_140B51060(tPath.wszText, tAccess.nValue, nAttributes, tDisposition.nValue);
    *phFile = hFile;
    if (hFile == (void*)-1)
    {
        const SystemError_140B51060 tError = { GetLastError() };
        return tError;
    }
    if (nMode == 6 || nMode == 7)
        SetFilePointer(hFile, 0, nullptr, 2);
    return (*(const SystemError_140B51060*)&g_000000014165C98C);
}

// A handle that isn't owned yet; being a struct decides its register later on.
struct OpenedFile_140B51060
{
    void* hFile;
};

struct OpenFile_140B51060 : File_140B51060
{
    OpenFile_140B51060() { hFile = (void*)-1; }
    ~OpenFile_140B51060()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
    SystemError_140B51060 Open(const char* szPath, int nMode)
    {
        OpenedFile_140B51060 tOpened = { (void*)-1 };
        const SystemError_140B51060 tError = sub_0000000140BC66E0(&tOpened.hFile, szPath, nMode, 0);
        hFile = tOpened.hFile;
        return tError;
    }
    bool Size(unsigned long long* pSize) const
    {
        long long nSize;
        if (!GetFileSizeEx(hFile, &nSize))
        {
            *pSize = 0;
            return false;
        }
        *pSize = nSize;
        return true;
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
    OpenFile_140B51060 tFile;
    const SystemError_140B51060 tOpened = tFile.Open(szPath, 2);
    if (tOpened.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B51060(szMessage, sizeof(szMessage), tOpened);
        return 1;
    }
    unsigned long long nSize;
    tFile.Size(&nSize);
    if ((unsigned int)nSize == 0)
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
