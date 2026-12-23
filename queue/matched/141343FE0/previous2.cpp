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

struct Sink_141343FE0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141343FE0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141343FE0* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_141343FE0
{
    void* aData[0x11];

    Writer_141343FE0();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141343FE0
{
    Category_141343FE0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141343FE0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141343FE0(Category_141343FE0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141343FE0();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_141343FE0()
{
    Category_141343FE0* pCategory = (*(Category_141343FE0**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141343FE0(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_141343FE0() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_141343FE0 if (IsLogged_141343FE0(4)) *LogMessage_141343FE0((*(Category_141343FE0**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_141343FE0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const int& nResult);
};
struct Slot_141343FE0
{
    unsigned long long nValue;

    __forceinline ICallback_141343FE0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_141343FE0*)(nValue & ~1ull) : (ICallback_141343FE0*)this;
    }
    __forceinline void operator()(int nResult) { Get()->Invoke(nResult); }
};

extern "C" __declspec(dllimport) void __stdcall WSASetLastError(int iError);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
struct OutStream_1407C1EE0;
OutStream_1407C1EE0* sub_00000001407C1EE0(OutStream_1407C1EE0* pStream, int nValue);   // 0x00000001407C1EE0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, int nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001407C1EE0((OutStream_1407C1EE0*)&tStream, nValue);
}
struct Packet_141343FE0
{
    const void* pData;                      // 0x00
    void* pOwned;                           // 0x08
    int nSize;                              // 0x10
    int nUsed;                              // 0x14
    int nFlags;                             // 0x18

    __forceinline Packet_141343FE0(const void* p, int n) : pData(p), pOwned(nullptr), nSize(n), nUsed(0), nFlags(0) {}
    __forceinline ~Packet_141343FE0() { sub_0000000140BB4BD0()->Free(pOwned); }
};
struct Socket_141343FE0;
int sub_000000014081E080(Socket_141343FE0* pSocket, Packet_141343FE0* pPacket);   // 0x000000014081E080
struct Write_141343FE0
{
    char pad00[0x10];
    const void* pData;                      // 0x10
    int nSize;                              // 0x18
    char pad1C[0xC];
    Slot_141343FE0 tCallback;              // 0x28

    int Run(Socket_141343FE0* pSocket);
};
// Writes the data to the socket; a failure is logged and handed to the callback. Returns the socket error.
// 0x0000000141343FE0
int Write_141343FE0::Run(Socket_141343FE0* pSocket)
{
    WSASetLastError(0);
    int nResult;
    {
        Packet_141343FE0 tPacket(pData, nSize);
        nResult = sub_000000014081E080(pSocket, &tPacket);
    }
    if (nResult)
    {
        int nError = WSAGetLastError();
        LOG_ERROR_141343FE0 << "Invalid call to socket write. status: " << nResult << ".";
        tCallback(nResult);
        return nError;
    }
    return WSAGetLastError();
}
