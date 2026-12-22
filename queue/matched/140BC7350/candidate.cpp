// Names the current thread for debuggers: uses SetThreadDescription where kernel32 has it (looked up once), and
// otherwise falls back to the older exception-based naming in 0x140BC72B0.
#include <string.h>
#include <malloc.h>
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t* szModule);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szName);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned long nFlags,
    const char* szSource, int nSource, wchar_t* szDest, int nDest);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
typedef long (__stdcall* SetThreadDescriptionFn)(void* hThread, const wchar_t* szDescription);

void sub_0000000140BC72B0(const char* szName);   // 0x0000000140BC72B0

// 0x0000000140BC7350
void sub_0000000140BC7350(const char* szName)
{
    static SetThreadDescriptionFn s_pfnSetThreadDescription =
        reinterpret_cast<SetThreadDescriptionFn>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetThreadDescription"));
    SetThreadDescriptionFn pfnSetThreadDescription = s_pfnSetThreadDescription;
    if (pfnSetThreadDescription)
    {
        wchar_t* szWide = static_cast<wchar_t*>(_alloca((strlen(szName) + 1) * sizeof(wchar_t)));
        MultiByteToWideChar(65001, 0, szName, -1, szWide, 0x3FFFFFFF);
        pfnSetThreadDescription(GetCurrentThread(), szWide);
    }
    else
    {
        sub_0000000140BC72B0(szName);
    }
}
