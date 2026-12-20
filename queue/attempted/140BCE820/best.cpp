extern "C" void* _alloca(unsigned long long nSize);
#pragma intrinsic(_alloca)

extern "C" __declspec(dllimport) int __stdcall GetComputerNameW(wchar_t* lpBuffer, unsigned long* nSize);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern const volatile int g_000000014165C98C; // 0x000000014165C98C

// Writes the computer name as UTF-8 into szName (780 bytes); returns the success code or a Windows error.
// 0x0000000140BCE820
unsigned long sub_0000000140BCE820(char* szName)
{
    wchar_t* szWide = (wchar_t*)_alloca(780 * sizeof(wchar_t));
    unsigned long nSize = 780;
    if (!GetComputerNameW(szWide, &nSize))
        return GetLastError();
    if (WideCharToMultiByte(65001, 0, szWide, -1, szName, 780, nullptr, nullptr))
        return g_000000014165C98C;
    return 122;
}
