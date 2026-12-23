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

struct Sink_1413950E0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1413950E0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1413950E0* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_1413950E0
{
    void* aData[0x11];

    Writer_1413950E0();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1413950E0
{
    Category_1413950E0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1413950E0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1413950E0(Category_1413950E0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1413950E0();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_1413950E0()
{
    Category_1413950E0* pCategory = (*(Category_1413950E0**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1413950E0(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_1413950E0() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_1413950E0 if (IsLogged_1413950E0(4)) *LogMessage_1413950E0((*(Category_1413950E0**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413950E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413950E0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1413950E0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413950E0(const Text_1413950E0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_1413950E0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_1413950E0& Append(const char* pText, unsigned long long nLength) { return *(Text_1413950E0*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
struct OutStream_1407C1EE0;
OutStream_1407C1EE0* sub_00000001407C1EE0(OutStream_1407C1EE0* pStream, int nValue);   // 0x00000001407C1EE0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, int nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001407C1EE0((OutStream_1407C1EE0*)&tStream, nValue);
}

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pSection);
struct Mutex_1413950E0
{
    char aSection[0x28];

    __forceinline void Lock() { EnterCriticalSection(aSection); }
    __forceinline void Unlock() { LeaveCriticalSection(aSection); }
};
struct Lock_1413950E0
{
    Mutex_1413950E0& tMutex;
    __forceinline Lock_1413950E0(Mutex_1413950E0& t) : tMutex(t) { tMutex.Lock(); }
    __forceinline ~Lock_1413950E0() { tMutex.Unlock(); }
};
struct Connection_1413950E0
{
    char pad000[0xB0];
    bool bReady;                            // 0xB0
    bool bPending;                          // 0xB1
    char pad0B2[0x190 - 0xB2];
    char* pQueued;                          // 0x190
    unsigned long long nQueued;             // 0x198
    char pad1A0[0x1C8 - 0x1A0];
    Mutex_1413950E0 tMutex;                // 0x1C8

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
    __forceinline void Send(const char* p, unsigned long long n) { sub_00000001413952D0(this, p, n); }
    static void sub_00000001413952D0(void* pThis, const char* pData, unsigned long long nSize);   // 0x00000001413952D0
};
struct Result_1413950E0
{
    bool bOk;                               // 0x00
    int nError;                             // 0x04
    Result_1413950E0(const Result_1413950E0& o) = default;
};
struct Handshake_1413950E0
{
    Connection_1413950E0* pConnection;     // 0x00
    StringView tName;                       // 0x08

    void OnDone(Result_1413950E0 tResult);
};
// The TLS handshake came back: sends what was waiting for it, or logs the failure.
// 0x00000001413950E0
void Handshake_1413950E0::OnDone(Result_1413950E0 tResult)
{
    Lock_1413950E0 tLock(pConnection->tMutex);
    Connection_1413950E0* p = pConnection;
    p->bPending = false;
    if (tResult.bOk && tResult.nError == 0)
    {
        p->bReady = true;
        pConnection->Flush();
    }
    else
    {
        LOG_ERROR_1413950E0 << "TLS Handshake to " << tName << " failed. Error code " << tResult.nError;
        p->bReady = false;
    }
}

