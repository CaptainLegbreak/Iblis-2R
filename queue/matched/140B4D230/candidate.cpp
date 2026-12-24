#include <malloc.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentDirectoryW(unsigned long nBufferLength, wchar_t* lpBuffer);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
    int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
extern const int g_000000014157AB8C; // 0x000000014157AB8C

// The unnamed import slot 0x14154E558 is GetCurrentDirectoryW: the caller 0x140AEC000 reports a failure as "Failed to
// get current directory. Error (%u): %s".
// Writes the current directory as UTF-8 (at most 780 bytes) to szPath; returns the success code, the Windows error,
// or ERROR_INSUFFICIENT_BUFFER (122) when it does not fit.
// 0x0000000140B4D230
unsigned long sub_0000000140B4D230(char* szPath)
{
    wchar_t* szWide = (wchar_t*)_alloca(780 * sizeof(wchar_t));
    unsigned long nLength = GetCurrentDirectoryW(780, szWide);
    if (!nLength)
        return GetLastError();
    if (nLength <= 780 && WideCharToMultiByte(65001, 0, szWide, -1, szPath, 780, nullptr, nullptr))
        return g_000000014157AB8C;
    return 122;
}
