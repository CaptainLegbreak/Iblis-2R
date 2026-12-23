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

struct Sink_141385F90
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141385F90
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141385F90* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_141385F90
{
    void* aData[0x11];

    Writer_141385F90();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141385F90
{
    Category_141385F90** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141385F90 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141385F90(Category_141385F90*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141385F90();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_141385F90()
{
    Category_141385F90* pCategory = (*(Category_141385F90**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141385F90(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_141385F90() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_141385F90 if (IsLogged_141385F90(4)) *LogMessage_141385F90((*(Category_141385F90**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141385F90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141385F90() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_141385F90(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_141385F90(const Text_141385F90& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_141385F90()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_141385F90& Append(const char* pText, unsigned long long nLength) { return *(Text_141385F90*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// An error: its category in the upper half, its code in the lower.
typedef unsigned long long Error_141385F90;

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_141385F90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Error_141385F90& tError, const Text_141385F90& tToken);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_141385F90
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline ICallback_141385F90* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_141385F90*)(nValue & ~1ull) : (ICallback_141385F90*)this;
    }
    __forceinline void operator()(Error_141385F90 tError, const Text_141385F90& tToken) { Get()->Invoke(tError, tToken); }
    __forceinline void Clear()
    {
        ICallback_141385F90* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Handler_1413867E0
{
    virtual void Slot0();
    virtual void SetResult(int n);
};
Handler_1413867E0* sub_00000001413ADAA0(unsigned long long nHash, void* pRegistry);   // 0x00000001413ADAA0
struct State_141385F90
{
    char pad00[0x40];
    Slot_141385F90 tHandler;               // 0x40
    void* pRegistry;                        // 0x68
    void* p70;                              // 0x70
    void* pTimer;                           // 0x78
};
struct Timeout_141385F90
{
    State_141385F90* pState;               // 0x00
    Slot_141385F90 tCallback;              // 0x08

    void Run();
};
// The token did not come in time: logs it, answers with an error and an empty token, and takes the request back.
// 0x0000000141385F90
void Timeout_141385F90::Run()
{
    pState->pTimer = nullptr;
    LOG_ERROR_141385F90 << "GetIgrAccountWebToken timed out";
    tCallback(0x500000017ULL, Text_141385F90());
    void* pRegistry = pState->pRegistry;
    Handler_1413867E0* pHandler = sub_00000001413ADAA0(0x3D6E4199C48BE8E3ULL, pRegistry);
    pHandler->SetResult(0);
    pState->tHandler.Clear();
}

