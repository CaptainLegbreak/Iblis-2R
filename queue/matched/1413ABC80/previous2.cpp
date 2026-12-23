// iblis: std:c++17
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

struct Sink_1413ABC80
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    unsigned char nMinLevel;                   // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1413ABC80
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1413ABC80* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
// The original's atomic read: a plain one between two barriers.
template <class T> __forceinline T LoadAtomic(const T& tValue)
{
    _ReadWriteBarrier();
    T t = tValue;
    _ReadWriteBarrier();
    return t;
}
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_1413ABC80
{
    void* aData[0x11];

    Writer_1413ABC80();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1413ABC80
{
    Category_1413ABC80** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1413ABC80 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1413ABC80(Category_1413ABC80*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1413ABC80();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_1413ABC80()
{
    Category_1413ABC80* pCategory = (*(Category_1413ABC80**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && LoadAtomic((*(long long*)&g_0000000141EBD620)))
        GetCurrentThreadId();
    return LoadAtomic(pCategory->pSink->nMinLevel);
}
inline bool IsLogged_1413ABC80(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_1413ABC80() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_1413ABC80 if (IsLogged_1413ABC80(4)) *LogMessage_1413ABC80((*(Category_1413ABC80**)g_0000000141EBD570), 4, "", 0).Stream()


struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413ABC80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413ABC80() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1413ABC80(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413ABC80(const Text_1413ABC80& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_1413ABC80()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_1413ABC80& Append(const char* pText, unsigned long long nLength) { return *(Text_1413ABC80*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413ABC80& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
struct OutStream_140326880;
OutStream_140326880* sub_0000000140326880(OutStream_140326880* pStream, unsigned long long nValue);   // 0x0000000140326880
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, unsigned long long nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_0000000140326880((OutStream_140326880*)&tStream, nValue);
}

struct Client_1413ABC80
{
    virtual bool IsConnected();
    virtual void Close();
    virtual void Send(const char* pData, unsigned long long nSize);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetPending();
};
Text_1413ABC80 sub_00000001413AA450(Client_1413ABC80* pClient);   // 0x00000001413AA450
// iblis: differs written as the function that returns the string, which is the same call

struct Handle_14131F280
{
    void* pState;                           // 0x00
    void* p08;                              // 0x08

    unsigned long long* Restart();   // 0x000000014131F280
    // non-original: the link saw what the callee touches; noalias says so to our optimiser
    __declspec(noalias) unsigned long long* Advance(const unsigned long long* pStep);   // 0x000000014131F420
};
struct Metrics_1413ABC80
{
    char pad00[0x40];
    Handle_14131F280 tWrites;               // 0x40
    Handle_14131F280 tBytes;                // 0x50
};
struct Limit_1413ABC80
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x180 - 0xAC];
    unsigned long long nValue;              // 0x180

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Variable_1413ABC80
{
    Limit_1413ABC80* pLimit;

    __forceinline void Check() const
    {
        if (pLimit && pLimit->IsOverride() && LoadAtomic((*(long long*)&g_0000000141EBD620)))
            GetCurrentThreadId();
    }
    __forceinline unsigned long long Get() const { Check(); return pLimit->nValue; }
};
struct Server_1413ABC80
{
    char pad000[0x48];
    Variable_1413ABC80 tLimit;             // 0x48
    char pad050[0x148 - 0x50];
    Metrics_1413ABC80* pMetrics;           // 0x148

};
struct Owner_1413ABC80
{
    char pad000[0x108];
    Server_1413ABC80* pServer;             // 0x108
};
struct ClientWriter_1413ABC80
{
    Owner_1413ABC80* pOwner;               // 0x00
    Client_1413ABC80** ppClient;           // 0x08

    void Write(const char* pData, unsigned long long nSize);
};
// Counts and sends the data, and closes the client when too much of it is still waiting.
// 0x00000001413ABC80
void ClientWriter_1413ABC80::Write(const char* pData, unsigned long long nSize)
{
    Owner_1413ABC80* const pFrom = pOwner;
    unsigned long long nBytes = nSize;
    if (Metrics_1413ABC80* pMetrics = pFrom->pServer->pMetrics)
    {
        pMetrics->tWrites.Restart();
        pOwner->pServer->pMetrics->tBytes.Advance(&nBytes);
    }
    (*ppClient)->Send(pData, nSize);
    unsigned long long nPending = (*ppClient)->GetPending();
    if (nPending > pOwner->pServer->tLimit.Get())
    {
        LOG_ERROR_1413ABC80 << "Client " << sub_00000001413AA450(*ppClient) << " has too much data pending for writes (" << nPending << ")";
        (*ppClient)->Close();
    }
}



