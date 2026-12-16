// 0x0000000140BD2550  returns the localized text for a message id: loads string 0x13EC + id from this module's
// resources and converts it to UTF-8 in a static buffer, falling back to the built-in English table.

struct HINSTANCE__;

extern "C" __declspec(dllimport) int __stdcall GetModuleHandleExW(unsigned long dwFlags, const wchar_t* lpModuleName, HINSTANCE__** phModule);
extern "C" __declspec(dllimport) int __stdcall LoadStringW(HINSTANCE__* hInstance, unsigned int uID, wchar_t* lpBuffer, int cchBufferMax);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
    int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern const wchar_t g_00000001417745C8[];   // 0x00000001417745C8
extern const char* const g_00000001416AC3D0[];   // 0x00000001416AC3D0
extern char g_00000001420937B0[0x300];   // 0x00000001420937B0

// 0x0000000140BD2550
const char* sub_0000000140BD2550(unsigned int nId)
{
    HINSTANCE__* hModule = nullptr;
    wchar_t szWide[0x100];
    GetModuleHandleExW(6, g_00000001417745C8, &hModule);
    if (LoadStringW(hModule, nId + 0x13EC, szWide, 0x100) == 0)
        return g_00000001416AC3D0[nId];
    if (WideCharToMultiByte(0xFDE9, 0, szWide, -1, g_00000001420937B0, 0x300, nullptr, nullptr) == 0)
        return g_00000001416AC3D0[nId];
    return g_00000001420937B0;
}
