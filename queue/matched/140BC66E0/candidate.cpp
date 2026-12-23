#include <string.h>

extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int nFlags, const char* szFrom, int nFromSize, wchar_t* wszTo, int nToSize);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* wszPath, unsigned int nAccess, unsigned int nShare, void* pSecurity, unsigned int nDisposition, unsigned int nFlags, void* hTemplate);
extern "C" __declspec(dllimport) unsigned int __stdcall SetFilePointer(void* hFile, int nDistance, int* pDistanceHigh, unsigned int nMethod);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

// An operating-system error code.
struct SystemError_140BC66E0
{
    unsigned int nCode;
};
extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in the image's registers

// The kinds of a CreateFileW argument and the UTF-16 path. Being structs decides which registers they get.
struct FileAccess_140BC66E0 { unsigned int nValue; };
struct Disposition_140BC66E0 { unsigned int nValue; };
struct WidePath_140BC66E0 { wchar_t* wszText; };

inline void AddOpenFlags_140BC66E0(unsigned int nFlags, unsigned int& nAttributes)
{
    if (nFlags & 2)
        nAttributes |= 0x20000000;      // no buffering
    if (nFlags & 4)
        nAttributes |= 0x10000000;      // random access
    else if (nFlags & 8)
        nAttributes |= 0x08000000;      // sequential scan
}

inline void* OpenWide_140BC66E0(const wchar_t* wszPath, unsigned int nAccess, unsigned int nAttributes, unsigned int nDisposition)
{
    return CreateFileW(wszPath, nAccess, 7, nullptr, nDisposition, nAttributes, nullptr);
}

// Opens a file by its UTF-8 path. nMode: 0 and 6 write, 1 and 7 read and write (made when missing), 2 read, 3 read and
// write (must exist), 4 write, 5 read and write (always made afresh); 6 and 7 append.
// 0x0000000140BC66E0
SystemError_140BC66E0 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags)
{
    Disposition_140BC66E0 tDisposition;
    unsigned int nAttributes = 0x80;
    FileAccess_140BC66E0 tAccess;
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
    AddOpenFlags_140BC66E0(nFlags, nAttributes);
    const WidePath_140BC66E0 tPath = { (wchar_t*)_alloca((strlen(szPath) + 1) * sizeof(wchar_t)) };
    MultiByteToWideChar(65001, 0, szPath, -1, tPath.wszText, 0x3FFFFFFF);
    void* const hFile = OpenWide_140BC66E0(tPath.wszText, tAccess.nValue, nAttributes, tDisposition.nValue);
    *phFile = hFile;
    if (hFile == (void*)-1)
    {
        const SystemError_140BC66E0 tError = { GetLastError() };
        return tError;
    }
    if (nMode == 6 || nMode == 7)
        SetFilePointer(hFile, 0, nullptr, 2);
    return (*(const SystemError_140BC66E0*)&g_000000014165C98C);
}
