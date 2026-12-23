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

struct Sink_14136D4D0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14136D4D0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14136D4D0* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14136D4D0
{
    void* aData[0x11];

    Writer_14136D4D0();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14136D4D0
{
    Category_14136D4D0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14136D4D0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14136D4D0(Category_14136D4D0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14136D4D0();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_14136D4D0()
{
    Category_14136D4D0* pCategory = (*(Category_14136D4D0**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_14136D4D0(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14136D4D0() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14136D4D0 if (IsLogged_14136D4D0(4)) *LogMessage_14136D4D0((*(Category_14136D4D0**)g_0000000141EBD570), 4, "", 0).Stream()

struct Error_14136D4D0
{
    int nCode;                              // 0x00
    int nDetail;                            // 0x04

    explicit operator bool() const { return nCode != 0 || nDetail != 0; }
};
sub_0000000140326C60_Stream* sub_0000000141128F40(sub_0000000140326C60_Stream* pStream, int nValue);   // 0x0000000141128F40
// iblis: differs it returns the stream, which the others do not use
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, int nValue)
{
    return *sub_0000000141128F40(&tStream, nValue);
}
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Error_14136D4D0& tError)
{
    return tStream << "Error(" << tError.nCode << ", " << tError.nDetail << ")";
}
struct Request_14136D4D0
{
    StringView tVersion;                    // 0x00

    void OnDone(const Error_14136D4D0& tError);
};
// Logs why the game version could not be set.
// 0x000000014136D4D0
void Request_14136D4D0::OnDone(const Error_14136D4D0& tError)
{
    if (tError)
        LOG_ERROR_14136D4D0 << "SetGameVersion(" << tVersion << ") failed: " << tError;
}
