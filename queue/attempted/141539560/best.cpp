// 0x0000000141539560  builds "<system directory>\<file name>" in a zero-filled local allocation, so a library can be
// loaded from the system directory by full path when the loader's own system-directory search flag is unavailable.

extern "C" __declspec(dllimport) unsigned int __stdcall GetSystemDirectoryW(wchar_t* pBuffer, unsigned int nSize);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int nFlags, unsigned long long nBytes);

extern "C" unsigned long long __cdecl wcslen(const wchar_t* pText);
#pragma intrinsic(wcslen)

// 0x0000000141539560
wchar_t* sub_0000000141539560(const wchar_t* pFileName)
{
    unsigned int nIndex = 0;
    wchar_t* pPath = nullptr;
    if (pFileName)
    {
        unsigned int nDirectory = GetSystemDirectoryW(nullptr, 0);
        pPath = (wchar_t*)LocalAlloc(0x40, (wcslen(pFileName) + (nDirectory + 1)) * sizeof(wchar_t));
        if (!pPath)
            return nullptr;
        unsigned int nLength = GetSystemDirectoryW(pPath, nDirectory);
        if (pPath[nLength - 1] != L'\\')
        {
            pPath[nLength] = L'\\';
            ++nLength;
        }
        for (; nIndex < wcslen(pFileName); ++nIndex)
            pPath[nIndex + nLength] = pFileName[nIndex];
    }
    return pPath;
}
