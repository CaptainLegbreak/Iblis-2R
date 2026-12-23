#include <chrono>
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

struct Sink_14138DD20
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14138DD20
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14138DD20* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14138DD20
{
    void* aData[0x11];

    Writer_14138DD20();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14138DD20
{
    Category_14138DD20** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14138DD20 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14138DD20(Category_14138DD20*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14138DD20();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_14138DD20()
{
    Category_14138DD20* pCategory = (*(Category_14138DD20**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_14138DD20(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14138DD20() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14138DD20 if (IsLogged_14138DD20(4)) *LogMessage_14138DD20((*(Category_14138DD20**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14138DD20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14138DD20() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14138DD20(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14138DD20(const Text_14138DD20& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_14138DD20()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14138DD20& Append(const char* pText, unsigned long long nLength) { return *(Text_14138DD20*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
inline unsigned int NowMilliseconds_14138DD20()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks((long long)time.qwValue); t -= Ticks(116444736000000000LL);
    return (unsigned int)std::chrono::duration_cast<std::chrono::milliseconds>(t).count();
}
sub_0000000140326C60_Stream* sub_0000000141128F40(sub_0000000140326C60_Stream* pStream, int nValue);   // 0x0000000141128F40
// iblis: differs it returns the stream, which the others do not use
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned int nValue)
{
    return *sub_0000000141128F40(&tStream, (int)nValue);
}
struct Module_14138DD20
{
    StringView tName;                       // 0x00
    char pad10[0x58];
};
struct Modules_14138DD20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool IsFlushing();

    char pad08[0x38];
    int nCurrent;                           // 0x40
    Module_14138DD20* pModules;            // 0x48
    char pad50[0x68];
    unsigned int nFlushStart;               // 0xB8

    void CheckFlush();
};
// Logs a module whose flush has been going for more than 15 seconds.
// 0x000000014138DD20
void Modules_14138DD20::CheckFlush()
{
    if (IsFlushing())
    {
        unsigned int nElapsed = NowMilliseconds_14138DD20() - nFlushStart;
        if (nElapsed > 15000)
            LOG_ERROR_14138DD20 << "Module " << pModules[nCurrent].tName << " stuck in flush for " << nElapsed / 1000 << " sec";
    }
}

