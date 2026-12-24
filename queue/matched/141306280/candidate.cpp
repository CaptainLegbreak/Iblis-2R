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

struct Sink_141306280
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141306280
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141306280* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_141306280
{
    void* aData[0x11];

    Writer_141306280();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141306280
{
    Category_141306280** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141306280 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141306280(Category_141306280*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141306280();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_141306280()
{
    Category_141306280* pCategory = (*(Category_141306280**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141306280(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_141306280() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_141306280 if (IsLogged_141306280(4)) *LogMessage_141306280((*(Category_141306280**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141306280
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141306280() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_141306280(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141306280(const Text_141306280& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_141306280()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_141306280& Append(const char* pText, unsigned long long nLength) { return *(Text_141306280*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct OutStream_1410AA330;
OutStream_1410AA330* sub_00000001410AA330(OutStream_1410AA330* pStream, int nValue);   // 0x00000001410AA330
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, int nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_00000001410AA330((OutStream_1410AA330*)&tStream, nValue);
}

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pSection);
struct Mutex_141306280
{
    char aSection[0x28];

    __forceinline void Lock() { EnterCriticalSection(aSection); }
    __forceinline void Unlock() { LeaveCriticalSection(aSection); }
};
struct Lock_141306280
{
    Mutex_141306280& tMutex;
    __forceinline Lock_141306280(Mutex_141306280& t) : tMutex(t) { tMutex.Lock(); }
    __forceinline ~Lock_141306280() { tMutex.Unlock(); }
};
struct Connection_141306280
{
    char pad000[0xB0];
    bool bReady;                            // 0xB0
    bool bPending;                          // 0xB1
    char pad0B2[0x190 - 0xB2];
    char* pQueued;                          // 0x190
    unsigned long long nQueued;             // 0x198
    char pad1A0[0x1C8 - 0x1A0];
    Mutex_141306280 tMutex;                // 0x1C8

    __forceinline void Flush()
    {
        bPending = false;
        if (nQueued)
        {
            Send(pQueued, nQueued);
            pQueued[0] = 0;
            nQueued = 0;
        }
    }
    __forceinline void Send(const char* p, unsigned long long n) { sub_0000000141306470(this, p, n); }
    static void sub_0000000141306470(void* pThis, const char* pData, unsigned long long nSize);   // 0x0000000141306470
};
struct Result_141306280
{
    bool bOk;                               // 0x00
    int nError;                             // 0x04
    Result_141306280(const Result_141306280& o) = default;
};
struct Handshake_141306280
{
    Connection_141306280* pConnection;     // 0x00
    StringView tName;                       // 0x08

    void OnDone(Result_141306280 tResult);
};
// The TLS handshake came back: sends what was waiting for it, or logs the failure.
// 0x0000000141306280
void Handshake_141306280::OnDone(Result_141306280 tResult)
{
    Lock_141306280 tLock(pConnection->tMutex);
    Connection_141306280* p = pConnection;
    p->bPending = false;
    if (tResult.bOk && tResult.nError == 0)
    {
        p->bReady = true;
        pConnection->Flush();
    }
    else
    {
        LOG_ERROR_141306280 << "TLS Handshake to " << tName << " failed. Error code " << tResult.nError;
        p->bReady = false;
    }
}

