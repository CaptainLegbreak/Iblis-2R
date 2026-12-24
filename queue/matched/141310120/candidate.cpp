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

struct Sink_141310120
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141310120
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141310120* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_141310120
{
    void* aData[0x11];

    Writer_141310120();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141310120
{
    Category_141310120** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141310120 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141310120(Category_141310120*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141310120();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_141310120()
{
    Category_141310120* pCategory = (*(Category_141310120**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141310120(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_141310120() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_141310120 if (IsLogged_141310120(4)) *LogMessage_141310120((*(Category_141310120**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141310120
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141310120() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_141310120(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141310120(const Text_141310120& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_141310120()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_141310120& Append(const char* pText, unsigned long long nLength) { return *(Text_141310120*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

struct WideText_141310120
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                    // 0x18

    __forceinline ~WideText_141310120()
    {
        if (!bNotOwned)
        {
            wchar_t* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
WideText_141310120 sub_00000001412A5B80(const Text_141310120& tText);   // 0x00000001412A5B80
// iblis: differs the same function under this file's names for the two string types
extern "C" __declspec(dllimport) void* __stdcall ShellExecuteW(void* hWindow, const wchar_t* szVerb, const wchar_t* szFile, const wchar_t* szArguments, const wchar_t* szDirectory, int nShow);
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_141310120& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
struct OutStream_1402DD390;
OutStream_1402DD390* sub_00000001402DD390(OutStream_1402DD390* pStream, unsigned long long nValue);   // 0x00000001402DD390
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, unsigned long long nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_00000001402DD390((OutStream_1402DD390*)&tStream, nValue);
}

// Opens a program; 0 when that worked, 1 when Windows refused it, 2 for any other failure.
// 0x0000000141310120
int sub_0000000141310120(const Text_141310120& tPath)
{
    unsigned long long nResult = (unsigned long long)ShellExecuteW(nullptr, L"open", sub_00000001412A5B80(tPath).pData, nullptr, nullptr, 5);
    if (nResult == 5)
        return 1;
    if (nResult < 32)
    {
        LOG_ERROR_141310120 << "ShellExecuteW(runas, " << tPath << ") failed with result " << nResult;
        return 2;
    }
    return 0;
}
