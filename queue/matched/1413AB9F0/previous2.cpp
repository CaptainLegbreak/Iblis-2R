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

struct Sink_1413AB9F0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1413AB9F0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1413AB9F0* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_1413AB9F0
{
    void* aData[0x11];

    Writer_1413AB9F0();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1413AB9F0
{
    Category_1413AB9F0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1413AB9F0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1413AB9F0(Category_1413AB9F0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1413AB9F0();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_1413AB9F0()
{
    Category_1413AB9F0* pCategory = (*(Category_1413AB9F0**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_1413AB9F0(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_1413AB9F0() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_1413AB9F0 if (IsLogged_1413AB9F0(4)) *LogMessage_1413AB9F0((*(Category_1413AB9F0**)g_0000000141EBD570), 4, "", 0).Stream()

#include <new>

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413AB9F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413AB9F0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1413AB9F0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413AB9F0(const Text_1413AB9F0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_1413AB9F0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_1413AB9F0& Append(const char* pText, unsigned long long nLength) { return *(Text_1413AB9F0*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413AB9F0& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}

struct Client_1413AB9F0
{
    virtual bool IsConnected();
    virtual void Close();
    virtual void Send(const char* pData, unsigned long long nSize);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetPending();
};
Text_1413AB9F0 sub_00000001413AA450(Client_1413AB9F0* pClient);   // 0x00000001413AA450
// iblis: differs written as the function that returns the string, which is the same call

// The shared counts of a client.
struct Counts_1413AB9F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool TryAdd()
    {
        int n;
        do
        {
            n = nUses.load(std::memory_order_relaxed);
            if (n == 0)
                return false;
        } while (!nUses.compare_exchange_strong(n, n + 1));
        return true;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
struct Weak_1413AB9F0
{
    Client_1413AB9F0* p;                   // 0x00
    Counts_1413AB9F0* pCounts;             // 0x08
};
struct Shared_1413AB9F0
{
    Client_1413AB9F0* p;                   // 0x00
    Counts_1413AB9F0* pCounts;             // 0x08

    __forceinline Shared_1413AB9F0(const Weak_1413AB9F0& t) : p(nullptr), pCounts(t.pCounts)
    {
        if (pCounts)
        {
            if (pCounts->TryAdd())
                p = t.p;
            else
                pCounts = nullptr;
        }
    }
    __forceinline ~Shared_1413AB9F0()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
struct Socket_1413AB9F0;
struct Sender_1413AB9F0;
// What the lambda captured.
struct alignas(16) Bound_1413AB9F0
{
    Sender_1413AB9F0* pThis;               // 0x00
    Shared_1413AB9F0* pClient;             // 0x08
};
struct Pair_1413AB9F0 { void* a[2]; };
struct FunctionImplBase
{
    virtual void Destroy(unsigned int nFlags);   // 0x000000014005F330
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(void* pWhere) = 0;
    virtual FunctionImplBase* CopyTo(void* pWhere) const = 0;
    virtual void* GetCallable() = 0;
};
struct Impl_1413AB9F0 : FunctionImplBase
{
    Pair_1413AB9F0 tBound;                // 0x08

    __forceinline Impl_1413AB9F0(const Bound_1413AB9F0& t) : tBound((const Pair_1413AB9F0&)t) {}
    void Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x00000001413AC3F0
    void GetTypeInfo() override;   // 0x000000014005F2E0
    FunctionImplBase* MoveTo(void* pWhere) override;   // 0x00000001413AC3D0
    FunctionImplBase* CopyTo(void* pWhere) const override;   // 0x00000001413AC3D0
    void* GetCallable() override;   // 0x000000014005F300
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1413AB9F0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int n);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_1413AB9F0
{
    unsigned long long nValue;
    char aStorage[0x20];

    template <typename F> __forceinline Slot_1413AB9F0(F tFunction) { new (this) Impl_1413AB9F0(static_cast<F&&>(tFunction)); }
    __forceinline ICallback_1413AB9F0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1413AB9F0*)(nValue & ~1ull) : (ICallback_1413AB9F0*)this;
    }
    __forceinline void operator()(int n) { Get()->Invoke(n); }
    __forceinline void Clear()
    {
        ICallback_1413AB9F0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

void sub_00000001413AA030(void* pTarget, char nKind, const char* pData, unsigned long long nSize, Slot_1413AB9F0* pCallback);   // 0x00000001413AA030
// iblis: differs the data and its size, which the other unit has as plain pointers
struct Sender_1413AB9F0
{
    char pad000[0x110];
    Weak_1413AB9F0 tClient;                // 0x110
    void* pSocket;                          // 0x120

    void Send(const StringView& tData);
};
// Sends the data when the client is still there and connected.
// 0x00000001413AB9F0
void Sender_1413AB9F0::Send(const StringView& tData)
{
    Shared_1413AB9F0 tShared(tClient);
    if (!tShared.p)
        return;
    if (!tShared.p->IsConnected())
    {
        LOG_ERROR_1413AB9F0 << "Client " << sub_00000001413AA450(tShared.p) << " attempted to send while disconnected";
        return;
    }
    Slot_1413AB9F0 tCallback(Bound_1413AB9F0{ this, &tShared });
    sub_00000001413AA030(pSocket, 1, tData.pData, tData.nSize, &tCallback);
    tCallback.Clear();
}

