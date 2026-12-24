// 0x0000000140B53CE0  loads the Aftermath library through a UTF-8 to wide conversion on the stack

typedef struct HINSTANCE__* HMODULE;

extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern const int g_000000014157AB8C;   // 0x000000014157AB8C

// 0x0000000140B53CE0
int sub_0000000140B53CE0(HMODULE* phModule)
{
    wchar_t* pszPath = (wchar_t*)_alloca(sizeof("GFSDK_Aftermath_Lib.x64.dll") * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, "GFSDK_Aftermath_Lib.x64.dll", -1, pszPath, 0x3FFFFFFF);
    HMODULE hModule = LoadLibraryW(pszPath);
    if (!hModule)
        return GetLastError();
    *phModule = hModule;
    return g_000000014157AB8C;
}
