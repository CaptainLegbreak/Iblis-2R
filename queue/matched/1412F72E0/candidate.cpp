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

struct Sink_1412F72E0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412F72E0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412F72E0* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412F72E0
{
    void* aData[0x11];

    Writer_1412F72E0();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412F72E0
{
    Category_1412F72E0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412F72E0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412F72E0(Category_1412F72E0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412F72E0();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412F72E0()
{
    Category_1412F72E0* pCategory = (*(Category_1412F72E0**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412F72E0(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412F72E0() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412F72E0 if (IsLogged_1412F72E0(4)) *LogMessage_1412F72E0((*(Category_1412F72E0**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412F72E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412F72E0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412F72E0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412F72E0(const Text_1412F72E0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_1412F72E0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412F72E0& Append(const char* pText, unsigned long long nLength) { return *(Text_1412F72E0*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// An error: its category in the upper half, its code in the lower.
typedef unsigned long long Error_1412F72E0;

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1412F72E0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Error_1412F72E0& tError, const Text_1412F72E0& tToken);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_1412F72E0
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline ICallback_1412F72E0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1412F72E0*)(nValue & ~1ull) : (ICallback_1412F72E0*)this;
    }
    __forceinline void operator()(Error_1412F72E0 tError, const Text_1412F72E0& tToken) { Get()->Invoke(tError, tToken); }
    __forceinline void Clear()
    {
        ICallback_1412F72E0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Handler_1412F7B30
{
    virtual void Slot0();
    virtual void SetResult(int n);
};
Handler_1412F7B30* sub_00000001413141F0(unsigned long long nHash, void* pRegistry);   // 0x00000001413141F0
struct State_1412F72E0
{
    char pad00[0x40];
    Slot_1412F72E0 tHandler;               // 0x40
    void* pRegistry;                        // 0x68
    void* p70;                              // 0x70
    void* pTimer;                           // 0x78
};
struct Timeout_1412F72E0
{
    State_1412F72E0* pState;               // 0x00
    Slot_1412F72E0 tCallback;              // 0x08

    void Run();
};
// The token did not come in time: logs it, answers with an error and an empty token, and takes the request back.
// 0x00000001412F72E0
void Timeout_1412F72E0::Run()
{
    pState->pTimer = nullptr;
    LOG_ERROR_1412F72E0 << "GetIgrAccountWebToken timed out";
    tCallback(0x500000017ULL, Text_1412F72E0());
    void* pRegistry = pState->pRegistry;
    Handler_1412F7B30* pHandler = sub_00000001413141F0(0x3D6E4199C48BE8E3ULL, pRegistry);
    pHandler->SetResult(0);
    pState->tHandler.Clear();
}

