#include "D2Assert.h"
struct GUID { unsigned long nData1; unsigned short nData2; unsigned short nData3; unsigned char aData4[8]; };
extern const GUID g_00000001415E3200;   // 0x00000001415E3200
extern "C" __declspec(dllimport) long __stdcall SHGetKnownFolderPath(const GUID& tFolder, unsigned long nFlags, void* hToken, wchar_t** pszPath);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pMemory);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long nFlags, const wchar_t* szWide, int nWide, char* szOut, int nOut, const char* szDefault, int* pUsedDefault);
extern const char g_0000000141D0ADC0[];   // 0x0000000141D0ADC0
extern const char g_0000000141EF9810[];   // 0x0000000141EF9810
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
bool sub_0000000140BB54D0(char* output, int capacity);   // 0x0000000140BB54D0
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
unsigned long sub_0000000140BC7800(const char* szPath, bool bCreateParents);   // 0x0000000140BC7800
bool sub_0000000140BC7740(const char* path);   // 0x0000000140BC7740

// The second parameter is stored at entry and never read; what it holds isn't known.
struct Unused_1407C33B0
{
    int n;                                  // 0x00
    int nHigh;                              // 0x04
};

__forceinline bool GetSavedGamesPath(char* szPath, int nSize)
{
    wchar_t* szWide;
    if (SHGetKnownFolderPath(g_00000001415E3200, 0x8000, nullptr, &szWide) != 0)
        return false;
    int bUsedDefault = 0;
    int nLength = WideCharToMultiByte(65001, 0, szWide, -1, szPath, nSize, nullptr, &bUsedDefault);
    CoTaskMemFree(szWide);
    return nLength != 0 && !bUsedDefault;
}

// The save folder: the game's folder in Saved Games, or its Save folder in the user's documents.
// 0x00000001407C33B0
// iblis: differs its callers' units declare it without the second parameter, which it never reads
bool sub_00000001407C33B0(char* szPath, Unused_1407C33B0 tUnused)
{
    char*& szFolder = szPath;   // non-original: the reference decides which stack slots the locals take
    Unused_1407C33B0 tCopy = tUnused;   // non-original: never read, as the original stores the parameter and drops it
    if (!szFolder) { FOG_DisplayHalt(6, g_00000001415F6C40, FOG_GetReturnAddress(), 0); exit(-1); }
    if (GetSavedGamesPath(szFolder, 0x30C))
        sub_0000000140BC6E70(szFolder, 0x30C, szFolder, g_0000000141D0ADC0);
    else if (sub_0000000140BB54D0(szFolder, 0x30C))
    {
        sub_0000000140BC6E70(szFolder, 0x30C, szFolder, g_0000000141D0ADC0);
        sub_0000000140BC6E70(szFolder, 0x30C, szFolder, "Save");
    }
    if (g_0000000141EF9810[0])
        sub_0000000140BC6E70(szFolder, 0x30C, szFolder, g_0000000141EF9810);
    sub_0000000140BC7800(szFolder, true);
    return sub_0000000140BC7740(szFolder);
}
