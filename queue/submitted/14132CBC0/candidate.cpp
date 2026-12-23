// iblis: std:c++17
#include <atomic>
#include <new>
#include <algorithm>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Sink_Log
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_Log
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_Log* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141EBD620))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_Log() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141EBD570), 4, "", 0).Stream()

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413A0190& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
struct OutStream_1410E7FB0;
OutStream_1410E7FB0* sub_00000001410E7FB0(OutStream_1410E7FB0* pStream, unsigned long long nValue);   // 0x00000001410E7FB0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, long nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, nValue);
}
#include <wchar.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szPath, unsigned long nSize);
extern "C" __declspec(dllimport) int __stdcall PathCanonicalizeW(wchar_t* szTo, const wchar_t* szFrom);
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
#pragma pack(push, 8)
struct StartupInfo
{
    unsigned long cb;
    wchar_t* lpReserved;
    wchar_t* lpDesktop;
    wchar_t* lpTitle;
    unsigned long dwX;
    unsigned long dwY;
    unsigned long dwXSize;
    unsigned long dwYSize;
    unsigned long dwXCountChars;
    unsigned long dwYCountChars;
    unsigned long dwFillAttribute;
    unsigned long dwFlags;
    unsigned short wShowWindow;
    unsigned short cbReserved2;
    unsigned char* lpReserved2;
    void* hStdInput;
    void* hStdOutput;
    void* hStdError;
};
struct ProcessInformation
{
    void* hProcess;
    void* hThread;
    unsigned long dwProcessId;
    unsigned long dwThreadId;
};
#pragma pack(pop)
extern "C" __declspec(dllimport) int __stdcall CreateProcessW(const wchar_t* szApplication, wchar_t* szCommand, void* pProcessAttributes, void* pThreadAttributes, int bInherit, unsigned long nFlags, void* pEnvironment, const wchar_t* szDirectory, StartupInfo* pStartup, ProcessInformation* pProcess);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hObject, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall GetExitCodeProcess(void* hProcess, unsigned long* pCode);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
#pragma intrinsic(wcslen)
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned long nValue)
{
    return *(sub_0000000140326C60_Stream*)sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, nValue);
}
struct WideString_140A2CEF0;
struct WideText_1414F82B0;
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
    Array_A2CEF0(const wchar_t* szFormat, ...);   // 0x0000000140BC15C0
    __forceinline Array_A2CEF0(const wchar_t* pText, unsigned long long nLength) { sub_0000000140A2CBF0((Array_A2CEF0*)this, pText, nLength); }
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
    __forceinline Array_A2CEF0 Left(unsigned long long nCount) const
    {
        if (nCount >= nSize)
            nCount = nSize;
        return Array_A2CEF0(pData, nCount);
    }
    static void sub_0000000140A2CBF0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0
    static void sub_000000014132E910(WideString_140A2CEF0* pString, const WideText_1414F82B0* pMore);   // 0x000000014132E910
};

// Asks the helper program whether the firewall lets the game through: its answer, -1 when it couldn't be started, -2 when it gave none.
// 0x000000014132CBC0
int sub_000000014132CBC0_IsAllowed()
{
    wchar_t szPath[0x104] = {};
    GetModuleFileNameW(nullptr, szPath, 0x104);
    wchar_t szProgram[0x104] = {};
    PathCanonicalizeW(szProgram, szPath);
    Array_A2CEF0 tDirectory(szPath, *szPath ? wcslen(szPath) : 0);
    const unsigned long long nSlash = tDirectory.RFind(L'\\');
    if (nSlash != Array_A2CEF0::npos)
        tDirectory = tDirectory.Left(nSlash);
    const Array_A2CEF0& tCommand = Array_A2CEF0(L"ClientSdkFirewallHelper.exe -check \"%s\"", szProgram);
    ProcessInformation tProcess = {};
    StartupInfo tStartup = {};
    tStartup.cb = sizeof(tStartup);
    if (!CreateProcessW(nullptr, tCommand.pData, nullptr, nullptr, 0, 0x8000020, nullptr, tDirectory.pData, &tStartup, &tProcess))
    {
        LOG_ERROR_Log << "Failed to run ClientSdkFirewallHelper.exe check: " << GetLastError();
        return -1;
    }
    WaitForSingleObject(tProcess.hProcess, 5000);
    unsigned long nCode = 0;
    const int bExited = GetExitCodeProcess(tProcess.hProcess, &nCode);
    CloseHandle(tProcess.hProcess);
    CloseHandle(tProcess.hThread);
    if (!bExited)
    {
        LOG_ERROR_Log << "Failed to wait for ClientSdkFirewallHelper.exe check: " << GetLastError();
        return -2;
    }
    return nCode;
}
