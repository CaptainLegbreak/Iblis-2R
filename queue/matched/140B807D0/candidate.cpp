// Source by chat 2r-fla4 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// iblis: lang:c
#include <string.h>
// libcurl's Curl_load_library (lib/system_win32.c), ANSI build.

typedef void* HMODULE;
typedef long long (*FARPROC)(void);
typedef HMODULE (*LOADLIBRARYEX_FN)(const char* lpLibFileName, void* hFile, unsigned long dwFlags);

__declspec(dllimport) HMODULE __stdcall GetModuleHandleA(const char* lpModuleName);
__declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* lpProcName);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(const char* lpLibFileName);
__declspec(dllimport) unsigned int __stdcall GetSystemDirectoryA(char* lpBuffer, unsigned int uSize);

unsigned char* sub_0000000141588A98(const unsigned char* pString, const unsigned char* pCharSet);   // 0x0000000141588A98
// iblis: differs _mbspbrk: its result is used here; the verified unit only forwards it

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

#define LOAD_WITH_ALTERED_SEARCH_PATH 0x00000008
#define LOAD_LIBRARY_SEARCH_SYSTEM32 0x00000800

// 0x0000000140B807D0
HMODULE sub_0000000140B807D0(const char* filename)
{
    HMODULE hModule = 0;
    LOADLIBRARYEX_FN pLoadLibraryEx = 0;

    HMODULE hKernel32 = GetModuleHandleA("kernel32");
    if (!hKernel32)
        return 0;

    pLoadLibraryEx = (LOADLIBRARYEX_FN)GetProcAddress(hKernel32, "LoadLibraryExA");

    if (sub_0000000141588A98((const unsigned char*)filename, (const unsigned char*)"\\/"))
    {
        hModule = pLoadLibraryEx ? pLoadLibraryEx(filename, 0, LOAD_WITH_ALTERED_SEARCH_PATH) : LoadLibraryA(filename);
    }
    else if (pLoadLibraryEx && GetProcAddress(hKernel32, "AddDllDirectory"))
    {
        hModule = pLoadLibraryEx(filename, 0, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    else
    {
        unsigned int systemdirlen = GetSystemDirectoryA(0, 0);
        if (systemdirlen)
        {
            unsigned long long filenamelen = strlen(filename);
            char* path = (char*)gpfn_0000000141998558(sizeof(char) * (systemdirlen + 1 + filenamelen));
            if (path && GetSystemDirectoryA(path, systemdirlen))
            {
                strcpy(path + strlen(path), "\\");
                strcpy(path + strlen(path), filename);
                hModule = pLoadLibraryEx ? pLoadLibraryEx(path, 0, LOAD_WITH_ALTERED_SEARCH_PATH) : LoadLibraryA(path);
            }
            gpfn_0000000141997548(path);
        }
    }
    return hModule;
}
