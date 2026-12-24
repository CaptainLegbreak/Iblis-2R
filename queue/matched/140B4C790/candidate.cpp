extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)
struct HINSTANCE__;
typedef HINSTANCE__* HMODULE;
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(HMODULE hModule, wchar_t* lpFilename, unsigned long nSize);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

// The success code (0).
extern const int g_000000014157AB8C;   // 0x000000014157AB8C

// Writes the executable's path into szPath (780 bytes) as UTF-8. Returns the success code, the GetModuleFileNameW
// error, or ERROR_INSUFFICIENT_BUFFER (0x7A) when the path does not fit.
// 0x0000000140B4C790
int sub_0000000140B4C790(char* szPath)
{
    wchar_t* szWide = (wchar_t*)_alloca(780 * sizeof(wchar_t));
    if (!GetModuleFileNameW(nullptr, szWide, 780))
        return (int)GetLastError();
    if (GetLastError() == 0x7A)
        return 0x7A;
    if (!WideCharToMultiByte(65001, 0, szWide, -1, szPath, 780, nullptr, nullptr))
        return 0x7A;
    return g_000000014157AB8C;
}
