#include <wchar.h>
extern "C" __declspec(dllimport) unsigned int __stdcall GetModuleFileNameW(void* hModule, wchar_t* lpFilename, unsigned int nSize);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int dwFlags, const char* lpSource, int cbSource, wchar_t* lpDest, int cchDest);
wchar_t* sub_00000001414E2B18(const wchar_t* pString, wchar_t nCharacter);   // 0x00000001414E2B18

// Builds a window title: the text, " - " (when there is a text) and the executable's file name.
// 0x0000000140B55930
size_t sub_0000000140B55930_BuildTitle(const char* pText, wchar_t* pOut, size_t nOut)
{
    const wchar_t* pSeparator = *pText ? L" - " : L"";
    wchar_t szModule[260];
    GetModuleFileNameW(nullptr, szModule, 260);
    wchar_t* pName = sub_00000001414E2B18(szModule, L'\\');
    if (pName)
        ++pName;
    else
        pName = szModule;
    int nWritten = MultiByteToWideChar(65001, 0, pText, -1, pOut, (int)nOut);
    int nText = nWritten > 0 ? nWritten - 1 : 0;
    size_t nTotal = wcslen(pName) + wcslen(pSeparator) + nText;
    if (pOut && nOut)
    {
        if (nOut < nTotal + 1)
            return 0;
        wcsncat_s(pOut, nOut, pSeparator, (size_t)-1);
        wcsncat_s(pOut, nOut, pName, (size_t)-1);
    }
    return nTotal;
}
