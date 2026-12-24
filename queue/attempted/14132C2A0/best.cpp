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
extern "C" void* memcpy(void*, const void*, size_t);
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
    __forceinline Array_A2CEF0() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    __forceinline void Erase(unsigned long long nFirst, unsigned long long nCount)
    {
        unsigned long long nEnd = nSize;
        if (nEnd > nFirst + nCount)
            nEnd = nFirst + nCount;
        if (nEnd == nFirst)
            return;
        const unsigned long long nTail = nSize - nEnd;
        if (nTail)
            memcpy(pData + nFirst, pData + nEnd, nTail * sizeof(wchar_t));
        pData[nFirst + nTail] = 0;
        nSize = nFirst + nTail;
    }
    __forceinline bool empty() const { return nSize == 0; }
    __forceinline wchar_t& back() { return pData[nSize - 1]; }
    __forceinline void PopBack()
    {
        const unsigned long long n = nSize - 1;
        pData[n] = 0;
        nSize = n;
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
extern "C" void* memcpy(void*, const void*, size_t);   // 0x00000001415714E0
#pragma intrinsic(wcslen)
struct Array_1401048D0
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_1401048D0(unsigned long long nSize) : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) { sub_000000014014C620(this, nSize); }
    __forceinline ~Array_1401048D0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    static void sub_000000014014C620(Array_1401048D0* pArray, unsigned long long nSize);   // 0x000000014014C620
};
struct ServiceConfig
{
    unsigned long nServiceType;             // 0x00
    unsigned long nStartType;               // 0x04
    unsigned long nErrorControl;            // 0x08
    wchar_t* szBinaryPath;                  // 0x10
};
extern "C" __declspec(dllimport) void* __stdcall OpenSCManagerW(const wchar_t* szMachine, const wchar_t* szDatabase, unsigned long nAccess);
extern "C" __declspec(dllimport) void* __stdcall OpenServiceW(void* hManager, const wchar_t* szService, unsigned long nAccess);
extern "C" __declspec(dllimport) int __stdcall CloseServiceHandle(void* hService);
extern "C" __declspec(dllimport) int __stdcall QueryServiceConfigW(void* hService, ServiceConfig* pConfig, unsigned long nSize, unsigned long* pNeeded);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

// The path of the Bonjour service's program, without quotes; empty when the service isn't installed.
// 0x000000014132C2A0
Array_A2CEF0 sub_000000014132C2A0()
{
    void* const hManager = OpenSCManagerW(nullptr, nullptr, 0x80000001);
    if (!hManager)
        return Array_A2CEF0();
    void* const hService = OpenServiceW(hManager, L"Bonjour Service", 1);
    if (!hService)
    {
        CloseServiceHandle(hManager);
        return Array_A2CEF0();
    }
    unsigned long nNeeded = 0;
    if (!QueryServiceConfigW(hService, nullptr, 0, &nNeeded) && GetLastError() != 122)
    {
        CloseServiceHandle(hService);
        CloseServiceHandle(hManager);
        return Array_A2CEF0();
    }
    Array_1401048D0 tBuffer(nNeeded);
    ServiceConfig* const pConfig = (ServiceConfig*)tBuffer.pData;
    const int bQueried = QueryServiceConfigW(hService, pConfig, (unsigned long)tBuffer.nCount, &nNeeded);
    CloseServiceHandle(hService);
    CloseServiceHandle(hManager);
    if (bQueried && pConfig->szBinaryPath)
    {
        Array_A2CEF0 tPath(pConfig->szBinaryPath, *pConfig->szBinaryPath ? wcslen(pConfig->szBinaryPath) : 0);
        while (tPath.nSize != 0 && tPath.pData[0] == L'"')
            tPath.Erase(0, 1);
        for (; tPath.nSize > 0; tPath.PopBack())
        {
            if (tPath.pData[tPath.nSize - 1] != L'"')
                break;
        }
        return tPath;
    }
    return Array_A2CEF0();
}
