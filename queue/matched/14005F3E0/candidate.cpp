#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
    int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

struct Argv_14005F3E0
{
    char** ppArgs;

    Argv_14005F3E0(char** p) : ppArgs(p) {}
    ~Argv_14005F3E0()
    {
        IAllocator* pAllocator = GetAllocator();
        if (ppArgs)
            pAllocator->Free(ppArgs);
    }
};

// Converts the wide argument list to UTF-8 in one block: the pointer table (null terminated), then the strings.
// Holds null when an argument cannot be converted.
// 0x000000014005F3E0
Argv_14005F3E0 sub_000000014005F3E0(int nArgs, wchar_t** ppArgs)
{
    size_t nTableSize = (nArgs + 1) * sizeof(char*);
    size_t nSize = nTableSize;
    for (int i = 0; i < nArgs; ++i)
    {
        int nLength = WideCharToMultiByte(0xFDE9, 0, ppArgs[i], -1, nullptr, 0, nullptr, nullptr);
        if (!nLength)
            return Argv_14005F3E0(nullptr);
        nSize += nLength;
    }

    size_t nTextSize = nSize - nTableSize;
    IAllocator* pAllocator = GetAllocator();
    if (!nSize)
        nSize = 1;
    char** ppResult = (char**)pAllocator->Allocate(nSize, 16);
    char** ppOut = ppResult;
    char* pText = (char*)ppResult + nTableSize;
    char* pEnd = pText + nTextSize;
    for (int i = 0; i < nArgs; ++i)
    {
        int nLength = WideCharToMultiByte(0xFDE9, 0, ppArgs[i], -1, pText, (int)(pEnd - pText), nullptr, nullptr);
        *ppOut++ = pText;
        pText += nLength;
    }
    *ppOut = nullptr;
    return Argv_14005F3E0(ppResult);
}
