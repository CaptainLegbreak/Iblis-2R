extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* lpOutputString);

// 0x0000000140BCE050
void sub_0000000140BCE050(const char* szText)
{
    int nLength = (int)strlen(szText);
    if (nLength > 0x3FF)
        nLength = 0x3FF;
    wchar_t* szWide = (wchar_t*)_alloca((nLength + 1) * sizeof(wchar_t));
    int nWritten = MultiByteToWideChar(65001, 0, szText, nLength, szWide, nLength);
    szWide[nWritten] = 0;
    OutputDebugStringW(szWide);
}
