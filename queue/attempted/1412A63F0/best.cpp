#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Sink_1412A63F0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412A63F0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412A63F0* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412A63F0
{
    void* aData[0x11];

    Writer_1412A63F0();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412A63F0
{
    Category_1412A63F0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412A63F0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412A63F0(Category_1412A63F0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412A63F0();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412A63F0()
{
    Category_1412A63F0* pCategory = (*(Category_1412A63F0**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412A63F0(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412A63F0() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412A63F0 if (IsLogged_1412A63F0(4)) *LogMessage_1412A63F0((*(Category_1412A63F0**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412A63F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412A63F0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412A63F0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412A63F0(const Text_1412A63F0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_1412A63F0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412A63F0& Append(const char* pText, unsigned long long nLength) { return *(Text_1412A63F0*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

struct WideText_1412A63F0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                    // 0x18

    __forceinline const wchar_t* c_str() const { return pData; }
    __forceinline ~WideText_1412A63F0()
    {
        if (!bNotOwned)
        {
            wchar_t* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
WideText_1412A63F0 sub_00000001412A5B80(const Text_1412A63F0& tText);   // 0x00000001412A5B80
// iblis: differs the same function under this file's names for the two string types
extern "C" __declspec(dllimport) void* __stdcall ShellExecuteW(void* hWindow, const wchar_t* szVerb, const wchar_t* szFile, const wchar_t* szArguments, const wchar_t* szDirectory, int nShow);
struct OutStream_141063CE0;
OutStream_141063CE0* sub_0000000141063CE0(OutStream_141063CE0* pStream, unsigned long long nValue);   // 0x0000000141063CE0
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, unsigned long long nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_0000000141063CE0((OutStream_141063CE0*)&tStream, nValue);
}

struct sub_0000000140B47280_String : WideText_1412A63F0
{
    sub_0000000140B47280_String(const wchar_t* szFormat, ...);   // 0x0000000140B47280
};
Text_1412A63F0 sub_000000014130AF90();   // 0x000000014130AF90
__forceinline unsigned long long Execute_1412A63F0(const wchar_t* szVerb, const wchar_t* szFile, const wchar_t* szArguments, const wchar_t* szDirectory, int nShow)
{
    return (unsigned long long)ShellExecuteW(nullptr, szVerb, szFile, szArguments, szDirectory, nShow);
}
__forceinline unsigned long long RunAs_1412A63F0(const wchar_t* szFile, const WideText_1412A63F0& tArguments, const Text_1412A63F0& tDirectory)
{
    return (unsigned long long)Execute_1412A63F0(L"runas", szFile, tArguments.pData, sub_00000001412A5B80(tDirectory).pData, 0);
}
// Starts the helper that lets a program through the Windows firewall.
// 0x00000001412A63F0
void sub_00000001412A63F0(const wchar_t* szProgram)
{
    Text_1412A63F0 tDirectory = sub_000000014130AF90();
    sub_0000000140B47280_String tArguments(L"-allow \"%s\"", szProgram);
    unsigned long long nResult = RunAs_1412A63F0(L"ClientSdkFirewallHelper.exe", tArguments, tDirectory);
    if (nResult < 32)
        LOG_ERROR_1412A63F0 << "Failed to start firewall helper: " << nResult;
}

