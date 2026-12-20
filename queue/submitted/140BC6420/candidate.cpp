#include <malloc.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned,unsigned,const char*,int,wchar_t*,int);
extern "C" __declspec(dllimport) int __stdcall MoveFileW(const wchar_t*, const wchar_t*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern const int g_000000014165C98C;   // 0x000000014165C98C

// Moves a file between two UTF-8 paths; returns the constant at 0x14165C98C on success, else the Windows error.
// 0x0000000140BC6420
unsigned long sub_0000000140BC6420(const char* pFrom, const char* pTo)
{
    auto nToLength = strlen(pTo);
    auto pWideTo = (wchar_t*)_alloca((nToLength + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, pTo, -1, pWideTo, 0x3fffffff);
    auto nFromLength = strlen(pFrom);
    auto pWideFrom = (wchar_t*)_alloca((nFromLength + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, pFrom, -1, pWideFrom, 0x3fffffff);
    if (!MoveFileW(pWideFrom, pWideTo))
        return GetLastError();
    return g_000000014165C98C;
}
