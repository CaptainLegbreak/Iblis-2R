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

struct Sink_141383D80
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141383D80
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141383D80* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_141383D80
{
    void* aData[0x11];

    Writer_141383D80();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141383D80
{
    Category_141383D80** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141383D80 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141383D80(Category_141383D80*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141383D80();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_141383D80()
{
    Category_141383D80* pCategory = (*(Category_141383D80**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141383D80(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_141383D80() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_141383D80 if (IsLogged_141383D80(4)) *LogMessage_141383D80((*(Category_141383D80**)g_0000000141EBD570), 4, "", 0).Stream()

struct Service_141383D80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(void* pTimer);
};
struct Forward_141383D80
{
    char pad000[0x28];
    Service_141383D80* pService;           // 0x28
    char pad030[0x2F0 - 0x30];
    void* pTimer;                           // 0x2F0
    bool bTimedOut;                         // 0x2F8
};
void sub_000000014137BAD0(void* pListener);   // 0x000000014137BAD0
struct Timeout_141383D80
{
    void* p00;                              // 0x00
    Forward_141383D80* pForward;           // 0x08
    char aListener[8];                      // 0x10

    void Run();
};
// The port forward took too long: logs it, drops the timer and tells the listener.
// 0x0000000141383D80
void Timeout_141383D80::Run()
{
    LOG_ERROR_141383D80 << "UPNP Forward timedout";
    pForward->pService->Cancel(pForward->pTimer);
    pForward->pTimer = nullptr;
    pForward->bTimedOut = true;
    sub_000000014137BAD0(aListener);
}
