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

struct Sink_1413A3B10
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1413A3B10
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1413A3B10* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_1413A3B10
{
    void* aData[0x11];

    Writer_1413A3B10();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1413A3B10
{
    Category_1413A3B10** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1413A3B10 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1413A3B10(Category_1413A3B10*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1413A3B10();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_1413A3B10()
{
    Category_1413A3B10* pCategory = (*(Category_1413A3B10**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1413A3B10(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_1413A3B10() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_1413A3B10 if (IsLogged_1413A3B10(4)) *LogMessage_1413A3B10((*(Category_1413A3B10**)g_0000000141EBD570), 4, "", 0).Stream()

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1413A3B10
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const bool& bBound, const unsigned short& nPort);
};
struct Slot_1413A3B10
{
    unsigned long long nValue;

    __forceinline ICallback_1413A3B10* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1413A3B10*)(nValue & ~1ull) : (ICallback_1413A3B10*)this;
    }
    __forceinline void operator()(bool bBound, unsigned short nPort) { Get()->Invoke(bBound, nPort); }
};

struct Server_1413A3B10
{
    char pad00[0x10];
    StringView tAddress;                    // 0x10
    char pad20[0x20];
    Slot_1413A3B10 tCallback;              // 0x40

    void OnBindError(const StringView& tText);
};
// Logs that the address could not be bound and tells the callback.
// 0x00000001413A3B10
void Server_1413A3B10::OnBindError(const StringView& tText)
{
    LOG_ERROR_1413A3B10 << "Failed to bind to address " << tAddress << ": " << tText;
    if (tCallback.Get())
        tCallback(false, 0);
}
