// iblis: std:c++17
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct WideString_140A2CEF0;
struct WideText_1414F82B0;
struct String_0000000140BC1610
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    wchar_t aBuffer[0x10];                  // 0x18

};
inline const unsigned long long& Min(const unsigned long long& a, const unsigned long long& b) { return a < b ? a : b; }
// A text of wide characters.
struct Array_A2CEF0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[0x10];                  // 0x18

    static const unsigned long long npos = ~0ull;
    Array_A2CEF0(const Array_A2CEF0& other);
    __forceinline Array_A2CEF0(const wchar_t* pText, unsigned long long nLength) { sub_0000000140A2CBF0((Array_A2CEF0*)this, pText, nLength); }
    __forceinline Array_A2CEF0(Array_A2CEF0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_0000000140A2CBF0(this, other.pData, other.nSize);
    }
    __forceinline ~Array_A2CEF0()
    {
        if (!bNotOwned)
        {
            wchar_t* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Array_A2CEF0& operator=(Array_A2CEF0&& other) { sub_000000014132E910((WideString_140A2CEF0*)this, (const WideText_1414F82B0*)&other); return *this; }
    __forceinline unsigned long long FindLastOf(const wchar_t* pSet, unsigned long long nPos, unsigned long long nCount) const
    {
        const unsigned long long nEnd = nSize;
        if (nEnd < nPos)
            nPos = nEnd;
        if (nEnd == 0)
            return npos;
        unsigned long long nLast = nEnd - 1;
        nPos = nPos >= nLast ? nLast : nPos;
        for (;; --nPos)
        {
            for (unsigned long long i = 0; i < nCount; ++i)
            {
                if (pData[nPos] == pSet[i])
                    return nPos;
            }
            if (nPos == 0)
                return npos;
        }
    }
    __forceinline unsigned long long RFind(wchar_t c, unsigned long long nPos = npos) const { return FindLastOf(&c, nPos, 1); }
    __forceinline Array_A2CEF0 From(unsigned long long nFirst) const { return Array_A2CEF0(pData + nFirst, nSize - nFirst); }
    __forceinline Array_A2CEF0 Left(unsigned long long nCount) const
    {
        return Array_A2CEF0(pData, Min(nCount, nSize));
    }
    static void sub_0000000140A2CBF0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0
    static void sub_000000014132E910(WideString_140A2CEF0* pString, const WideText_1414F82B0* pMore);   // 0x000000014132E910
};

#include <wchar.h>
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
#pragma intrinsic(wcslen)
extern "C" __declspec(dllimport) int __stdcall SHGetSpecialFolderPathW(void* hWindow, wchar_t* szPath, int nFolder, int bCreate);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(const wchar_t* szPath, void* pSecurity);
void sub_000000014116AA40(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x000000014116AA40
Array_A2CEF0 sub_000000014132C2A0();   // 0x000000014132C2A0

// Where the Bonjour service is: where it is installed already, or the place for it under Program Files, whose folders are made.
// 0x000000014132C580
Array_A2CEF0 sub_000000014132C580()
{
    Array_A2CEF0 tInstalled = sub_000000014132C2A0();
    if (tInstalled.nSize != 0)
        return tInstalled;
    wchar_t szFolder[0x104] = {};
    SHGetSpecialFolderPathW(nullptr, szFolder, 0x26, 1);
    Array_A2CEF0 tPath(szFolder, *szFolder ? wcslen(szFolder) : 0);
    sub_000000014116AA40(&tPath, L"\\Blizzard", 9);
    CreateDirectoryW(tPath.pData, nullptr);
    sub_000000014116AA40(&tPath, L"\\Bonjour Service", 16);
    CreateDirectoryW(tPath.pData, nullptr);
    const Array_A2CEF0 tFolder(tPath.pData, tPath.nSize);
    sub_000000014116AA40(&tPath, L"\\mDNSResponder.exe", 18);
    return tPath;
}
