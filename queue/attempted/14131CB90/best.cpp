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

struct Sink_14131CB90
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14131CB90
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14131CB90* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_14131CB90
{
    void* aData[0x11];

    Writer_14131CB90();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14131CB90
{
    Category_14131CB90** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14131CB90 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14131CB90(Category_14131CB90*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14131CB90();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_14131CB90()
{
    Category_14131CB90* pCategory = (*(Category_14131CB90**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_14131CB90(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_14131CB90() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_14131CB90 if (IsLogged_14131CB90(4)) *LogMessage_14131CB90((*(Category_14131CB90**)g_0000000141DCE1A0), 4, "", 0).Stream()

#include <new>

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14131CB90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14131CB90() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14131CB90(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_14131CB90(const Text_14131CB90& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_14131CB90()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_14131CB90& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}

// Where a client is: a kind and its text.
struct Address_14131CB90
{
    unsigned long long n00;                 // 0x00
    Text_14131CB90 tText;                   // 0x08
};
sub_00000001402DD770_Stream* sub_00000001412E87A0(sub_00000001402DD770_Stream* pStream, void* pSource);   // 0x00000001412E87A0
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Address_14131CB90& tAddress)
{
    return *sub_00000001412E87A0(&tStream, (void*)&tAddress);
}
struct Client_14131CB90
{
    virtual bool IsConnected();
    virtual void Close();
    virtual void Send(const char* pData, unsigned long long nSize);
    virtual void Slot3();
    virtual Address_14131CB90 GetAddress();
    virtual void Slot5();
    virtual unsigned long long GetPending();
};

// The shared counts of a client.
struct Counts_14131CB90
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
struct Weak_14131CB90
{
    Client_14131CB90* p;                   // 0x00
    Counts_14131CB90* pCounts;             // 0x08
};
struct Shared_14131CB90
{
    Client_14131CB90* p;                   // 0x00
    Counts_14131CB90* pCounts;             // 0x08

    __forceinline Shared_14131CB90(const Weak_14131CB90& t) : p(nullptr), pCounts(t.pCounts)
    {
        if (pCounts)
        {
            if (pCounts->TryAdd())
                p = t.p;
            else
                pCounts = nullptr;
        }
    }
    __forceinline ~Shared_14131CB90()
    {
        if (pCounts)
            pCounts->Release();
    }
    __forceinline Client_14131CB90* operator->() const { return p; }
    __forceinline Client_14131CB90& operator*() const { return *p; }
};
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
struct Socket_14131CB90;
struct Sender_14131CB90;
// What the lambda captured.
struct alignas(16) Bound_14131CB90
{
    Sender_14131CB90* pThis;               // 0x00
    Shared_14131CB90* pClient;             // 0x08
};
struct Pair_14131CB90 { void* a[2]; };
struct FunctionImplBase
{
    virtual void Destroy(unsigned int nFlags);   // 0x000000014005F110
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(void* pWhere) = 0;
    virtual FunctionImplBase* CopyTo(void* pWhere) const = 0;
    virtual void* GetCallable() = 0;
};
struct Impl_14131CB90 : FunctionImplBase
{
    Pair_14131CB90 tBound;                // 0x08

    __forceinline Impl_14131CB90(const Bound_14131CB90& t) : tBound((const Pair_14131CB90&)t) {}
    void Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x000000014131D590
    void GetTypeInfo() override;   // 0x000000014005F0C0
    FunctionImplBase* MoveTo(void* pWhere) override;   // 0x000000014131D570
    FunctionImplBase* CopyTo(void* pWhere) const override;   // 0x000000014131D570
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_14131CB90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int n);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_14131CB90
{
    unsigned long long nValue;
    char aStorage[0x20];

    template <typename F> __forceinline Slot_14131CB90(F tFunction) { new (this) Impl_14131CB90(static_cast<F&&>(tFunction)); }
    __forceinline ICallback_14131CB90* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_14131CB90*)(nValue & ~1ull) : (ICallback_14131CB90*)this;
    }
    __forceinline void operator()(int n) { Get()->Invoke(n); }
    __forceinline void Clear()
    {
        ICallback_14131CB90* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

void sub_000000014131B2F0(void* pTarget, char nKind, const char* pData, unsigned long long nSize, Slot_14131CB90* pCallback);   // 0x000000014131B2F0
// iblis: differs the data and its size, which the other unit has as plain pointers
struct Sender_14131CB90
{
    char pad000[0x110];
    Weak_14131CB90 tClient;                // 0x110
    void* pSocket;                          // 0x120

    void Send(const StringView& tData);
};
// Sends the data when the client is still there and connected.
static __forceinline Address_14131CB90 Describe(const Shared_14131CB90& t) { return t.p->GetAddress(); }
static __forceinline Address_14131CB90 Describe2(Client_14131CB90* p) { return p->GetAddress(); }
static __forceinline Address_14131CB90 Describe3(Client_14131CB90& t) { return t.GetAddress(); }
// 0x000000014131CB90
void Sender_14131CB90::Send(const StringView& tData)
{
    Shared_14131CB90 tShared(tClient);
    if (!tShared.p)
        return;
    if (!tShared.p->IsConnected())
    {
        LOG_ERROR_14131CB90 << "Client " << Describe3(*tShared.p) << " attempted to send while disconnected";
        return;
    }
    Slot_14131CB90 tCallback(Bound_14131CB90{ this, &tShared });
    sub_000000014131B2F0(pSocket, 1, tData.pData, tData.nSize, &tCallback);
    tCallback.Clear();
}

