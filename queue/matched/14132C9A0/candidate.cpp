#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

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

struct Sink_14132C9A0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14132C9A0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14132C9A0* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14132C9A0
{
    void* aData[0x11];

    Writer_14132C9A0();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14132C9A0
{
    Category_14132C9A0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14132C9A0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14132C9A0(Category_14132C9A0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14132C9A0();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_14132C9A0()
{
    Category_14132C9A0* pCategory = (*(Category_14132C9A0**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_14132C9A0(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14132C9A0() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14132C9A0 if (IsLogged_14132C9A0(4)) *LogMessage_14132C9A0((*(Category_14132C9A0**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14132C9A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14132C9A0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14132C9A0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14132C9A0(const Text_14132C9A0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_14132C9A0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14132C9A0& Append(const char* pText, unsigned long long nLength) { return *(Text_14132C9A0*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

struct WideText_14132C9A0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                    // 0x18

    __forceinline const wchar_t* c_str() const { return pData; }
    __forceinline ~WideText_14132C9A0()
    {
        if (!bNotOwned)
        {
            wchar_t* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
WideText_14132C9A0 sub_000000014132C130(const Text_14132C9A0& tText);   // 0x000000014132C130
// iblis: differs the same function under this file's names for the two string types
extern "C" __declspec(dllimport) void* __stdcall ShellExecuteW(void* hWindow, const wchar_t* szVerb, const wchar_t* szFile, const wchar_t* szArguments, const wchar_t* szDirectory, int nShow);
struct OutStream_1410E7FB0;
OutStream_1410E7FB0* sub_00000001410E7FB0(OutStream_1410E7FB0* pStream, unsigned long long nValue);   // 0x00000001410E7FB0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned long long nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, nValue);
}

struct sub_0000000140BC15C0_String : WideText_14132C9A0
{
    sub_0000000140BC15C0_String(const wchar_t* szFormat, ...);   // 0x0000000140BC15C0
};
Text_14132C9A0 sub_0000000141399DF0();   // 0x0000000141399DF0
__forceinline unsigned long long Execute_14132C9A0(const wchar_t* szVerb, const wchar_t* szFile, const wchar_t* szArguments, const wchar_t* szDirectory, int nShow)
{
    return (unsigned long long)ShellExecuteW(nullptr, szVerb, szFile, szArguments, szDirectory, nShow);
}
__forceinline unsigned long long RunAs_14132C9A0(const wchar_t* szFile, const WideText_14132C9A0& tArguments, const Text_14132C9A0& tDirectory)
{
    return (unsigned long long)Execute_14132C9A0(L"runas", szFile, tArguments.pData, sub_000000014132C130(tDirectory).pData, 0);
}
// Starts the helper that lets a program through the Windows firewall.
// 0x000000014132C9A0
void sub_000000014132C9A0(const wchar_t* szProgram)
{
    Text_14132C9A0 tDirectory = sub_0000000141399DF0();
    sub_0000000140BC15C0_String tArguments(L"-allow \"%s\"", szProgram);
    unsigned long long nResult = RunAs_14132C9A0(L"ClientSdkFirewallHelper.exe", tArguments, tDirectory);
    if (nResult < 32)
        LOG_ERROR_14132C9A0 << "Failed to start firewall helper: " << nResult;
}

