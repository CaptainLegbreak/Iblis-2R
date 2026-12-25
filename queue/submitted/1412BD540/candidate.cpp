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

struct Sink_1412BD540
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412BD540
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412BD540* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412BD540
{
    void* aData[0x11];

    Writer_1412BD540();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412BD540
{
    Category_1412BD540** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412BD540 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412BD540(Category_1412BD540*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412BD540();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412BD540()
{
    Category_1412BD540* pCategory = (*(Category_1412BD540**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1412BD540(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412BD540() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412BD540 if (IsLogged_1412BD540(4)) *LogMessage_1412BD540((*(Category_1412BD540**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1412BD540
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const int& nResult);
};
struct Slot_1412BD540
{
    unsigned long long nValue;

    __forceinline ICallback_1412BD540* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1412BD540*)(nValue & ~1ull) : (ICallback_1412BD540*)this;
    }
    __forceinline void operator()(int nResult) { Get()->Invoke(nResult); }
};

extern "C" __declspec(dllimport) void __stdcall WSASetLastError(int iError);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
struct OutStream_1410AA330;
OutStream_1410AA330* sub_00000001410AA330(OutStream_1410AA330* pStream, int nValue);   // 0x00000001410AA330
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, int nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_00000001410AA330((OutStream_1410AA330*)&tStream, nValue);
}
struct Packet_1412BD540
{
    const void* pData;                      // 0x00
    void* pOwned;                           // 0x08
    int nSize;                              // 0x10
    int nUsed;                              // 0x14
    int nFlags;                             // 0x18

    __forceinline Packet_1412BD540(const void* p, int n) : pData(p), pOwned(nullptr), nSize(n), nUsed(0), nFlags(0) {}
    __forceinline ~Packet_1412BD540() { sub_0000000140B3AC60()->Free(pOwned); }
};
struct Probe_1407ACF60;
int sub_00000001407ACF60(Probe_1407ACF60* pThis, void* pArg);   // 0x00000001407ACF60
struct Write_1412BD540
{
    char pad00[0x10];
    const void* pData;                      // 0x10
    int nSize;                              // 0x18
    char pad1C[0xC];
    Slot_1412BD540 tCallback;              // 0x28

    int Run(Probe_1407ACF60* pSocket);
};
// Writes the data to the socket; a failure is logged and handed to the callback. Returns the socket error.
// 0x00000001412BD540
int Write_1412BD540::Run(Probe_1407ACF60* pSocket)
{
    WSASetLastError(0);
    int nResult;
    {
        Packet_1412BD540 tPacket(pData, nSize);
        nResult = sub_00000001407ACF60(pSocket, (void*)&tPacket);
    }
    if (nResult)
    {
        int nError = WSAGetLastError();
        LOG_ERROR_1412BD540 << "Invalid call to socket write. status: " << nResult << ".";
        tCallback(nResult);
        return nError;
    }
    return WSAGetLastError();
}
