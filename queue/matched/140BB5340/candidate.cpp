struct HINSTANCE__;
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(HINSTANCE__* hModule, wchar_t* lpFilename, unsigned long nSize);
extern "C" __declspec(dllimport) int __stdcall PathCanonicalizeW(wchar_t* pszBuf, const wchar_t* pszPath);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
    int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

// 0x0000000140BB5340
int sub_0000000140BB5340(void* pThis, char* pBuffer, unsigned long long nBufferSize)
{
    wchar_t szModule[260] = {};
    GetModuleFileNameW(nullptr, szModule, 260);
    wchar_t szPath[260];
    PathCanonicalizeW(szPath, szModule);
    return WideCharToMultiByte(0xFDE9, 0, szPath, -1, pBuffer, (int)nBufferSize, nullptr, nullptr);
}
