// iblis: std:c++17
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

struct Sink_14131CE20
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    unsigned char nMinLevel;                   // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14131CE20
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14131CE20* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
// The original's atomic read: a plain one between two barriers.
template <class T> __forceinline T LoadAtomic(const T& tValue)
{
    _ReadWriteBarrier();
    T t = tValue;
    _ReadWriteBarrier();
    return t;
}
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_14131CE20
{
    void* aData[0x11];

    Writer_14131CE20();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14131CE20
{
    Category_14131CE20** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14131CE20 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14131CE20(Category_14131CE20*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14131CE20();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_14131CE20()
{
    Category_14131CE20* pCategory = (*(Category_14131CE20**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && LoadAtomic((*(long long*)&g_0000000141DCE268)))
        GetCurrentThreadId();
    return LoadAtomic(pCategory->pSink->nMinLevel);
}
inline bool IsLogged_14131CE20(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_14131CE20() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_14131CE20 if (IsLogged_14131CE20(4)) *LogMessage_14131CE20((*(Category_14131CE20**)g_0000000141DCE1A0), 4, "", 0).Stream()


struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14131CE20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14131CE20() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14131CE20(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_14131CE20(const Text_14131CE20& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_14131CE20()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_14131CE20& Append(const char* pText, unsigned long long nLength) { return *(Text_14131CE20*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_14131CE20& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
struct OutStream_1402DD390;
OutStream_1402DD390* sub_00000001402DD390(OutStream_1402DD390* pStream, unsigned long long nValue);   // 0x00000001402DD390
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, unsigned long long nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_00000001402DD390((OutStream_1402DD390*)&tStream, nValue);
}

struct Client_14131CE20
{
    virtual bool IsConnected();
    virtual void Close();
    virtual void Send(const char* pData, unsigned long long nSize);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetPending();
};
Text_14131CE20 sub_00000001413AA450(Client_14131CE20* pClient);   // 0x00000001413AA450
// iblis: differs written as the function that returns the string, which is the same call

struct Handle_141298CD0
{
    void* pState;                           // 0x00
    void* p08;                              // 0x08

    unsigned long long* Restart();   // 0x0000000141298CD0
    // non-original: the link saw what the callee touches; noalias says so to our optimiser
    __declspec(noalias) unsigned long long* Advance(const unsigned long long* pStep);   // 0x0000000141298E70
};
struct Metrics_14131CE20
{
    char pad00[0x40];
    Handle_141298CD0 tWrites;               // 0x40
    Handle_141298CD0 tBytes;                // 0x50
};
struct Limit_14131CE20
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x180 - 0xAC];
    unsigned long long nValue;              // 0x180

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Variable_14131CE20
{
    Limit_14131CE20* pLimit;

    __forceinline void Check() const
    {
        if (pLimit && pLimit->IsOverride() && LoadAtomic((*(long long*)&g_0000000141DCE268)))
            GetCurrentThreadId();
    }
    __forceinline unsigned long long Get() const { Check(); return pLimit->nValue; }
};
struct Server_14131CE20
{
    char pad000[0x48];
    Variable_14131CE20 tLimit;             // 0x48
    char pad050[0x148 - 0x50];
    Metrics_14131CE20* pMetrics;           // 0x148

};
struct Owner_14131CE20
{
    char pad000[0x108];
    Server_14131CE20* pServer;             // 0x108
};
struct ClientWriter_14131CE20
{
    Owner_14131CE20* pOwner;               // 0x00
    Client_14131CE20** ppClient;           // 0x08

    void Write(const char* pData, unsigned long long nSize);
};
// Counts and sends the data, and closes the client when too much of it is still waiting.
// 0x000000014131CE20
void ClientWriter_14131CE20::Write(const char* pData, unsigned long long nSize)
{
    Owner_14131CE20* const pFrom = pOwner;
    unsigned long long nBytes = nSize;
    if (Metrics_14131CE20* pMetrics = pFrom->pServer->pMetrics)
    {
        pMetrics->tWrites.Restart();
        pOwner->pServer->pMetrics->tBytes.Advance(&nBytes);
    }
    (*ppClient)->Send(pData, nSize);
    unsigned long long nPending = (*ppClient)->GetPending();
    if (nPending > pOwner->pServer->tLimit.Get())
    {
        LOG_ERROR_14131CE20 << "Client " << sub_00000001413AA450(*ppClient) << " has too much data pending for writes (" << nPending << ")";
        (*ppClient)->Close();
    }
}



