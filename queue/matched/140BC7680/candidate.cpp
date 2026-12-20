#include <string.h>
#include <malloc.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned, const char*, int, wchar_t*, int);
extern "C" __declspec(dllimport) int __stdcall SetCurrentDirectoryW(const wchar_t*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern const int g_000000014165C98C;   // 0x000000014165C98C
extern char g_0000000141EF9B20[];   // 0x0000000141EF9B20

// Makes the working directory (the UTF-8 path that 0x1400881B0 logs as "Working in") the process's current
// directory; returns the constant at 0x14165C98C on success, else the Windows error.
// 0x0000000140BC7680
unsigned long sub_0000000140BC7680()
{
    auto nLength = strlen(g_0000000141EF9B20);
    auto pWide = (wchar_t*)_alloca((nLength + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, g_0000000141EF9B20, -1, pWide, 0x3fffffff);
    if (!SetCurrentDirectoryW(pWide))
        return GetLastError();
    return g_000000014165C98C;
}
