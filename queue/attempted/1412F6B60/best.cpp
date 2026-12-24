// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141311330() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141311330(const Value_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141311330;
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141311330(const Text_141311330& tName, Value_141311330 tDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const double& fDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const bool& bDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
    }
};

// An open hash table that starts empty.
struct Table_141311330
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141311330() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

// A queue that starts empty.
struct Queue_141311330
{
    unsigned long long nBlock;              // 0x00
    void* a08[4];                           // 0x08

    __forceinline Queue_141311330() { for (int i = 0; i < 4; ++i) a08[i] = nullptr; nBlock = 1; }
};

extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct Scheduler;
struct IgrConnection;
struct ICallback
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern void* g_0000000141713BA0[];   // 0x0000000141713BA0
struct StartCallback
{
    const void* pVtbl;                      // 0x00
    IgrConnection* pOwner;                  // 0x08

    __forceinline StartCallback(IgrConnection* p) : pVtbl(g_0000000141713BA0), pOwner(p) {}
};
struct Function
{
    alignas(8) char aStorage[0x28];

    __forceinline Function(IgrConnection* pOwner) { new (aStorage) StartCallback(pOwner); }
    __forceinline ICallback* Get()
    {
        const unsigned long long nValue = *(unsigned long long*)aStorage;
        return (nValue & 1) ? (ICallback*)(nValue & ~1ull) : (ICallback*)this;
    }
    __forceinline ~Function()
    {
        if (ICallback* const p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Timer;
struct Scheduler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Timer* Start(const Text_141311330& tName, int nMilliseconds, Function&& tCallback);
};
struct Listener
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnReady();
};
struct Module
{
    virtual void Slot0();
    virtual void Attach(void* pListener);
};
struct Handler_1412F7B30;
Handler_1412F7B30* sub_00000001413141F0(unsigned long long nHash, void* pRegistry);   // 0x00000001413141F0
void sub_00000001409F2360();   // 0x00000001409F2360
void* sub_000000014131E1A0(int nVersion, void* pTransport);   // 0x000000014131E1A0
extern const char g_0000000141713C00[];   // 0x0000000141713C00
extern const char g_0000000141713C18[];   // 0x0000000141713C18

// Stand in for the compiler's vtable stores.
struct ConnectionBase
{
    const void* pVtbl;                      // 0x00
    const void* pModuleVtbl;                // 0x08

    __forceinline ConnectionBase() : pVtbl(g_0000000141713C18), pModuleVtbl(g_0000000141713C00) {}
};
// The connection to the server for internet cafes.
struct IgrConnection : ConnectionBase
{
    Scheduler* pScheduler;                  // 0x10
    void* p18;                              // 0x18
    Listener* pListener;                    // 0x20
    Module* pModule;                        // 0x28
    ConfigVar_141311330 tServer;            // 0x30
    Queue_141311330 tQueue;                 // 0x40
    void* pRegistry;                        // 0x68
    Timer* pTimer;                          // 0x70
    Timer* pTimeout;                        // 0x78
    bool bEnabled;                          // 0x80
    void* p88;                              // 0x88
    void* p90;                              // 0x90

    __forceinline void Connect(const int& nVersion, void* const& pTransport)
    {
        sub_00000001409F2360();
        pRegistry = sub_000000014131E1A0(nVersion, pTransport);
    }
    IgrConnection(Scheduler* pSchedulerIn, void* p18In, Listener* pListenerIn, int nVersion, void* pTransport);
};

// "wss://connect-igr.classic.blizzard.com"; named, since the original reads its first character
extern const char g_0000000141713AE0[39];   // 0x0000000141713AE0
template <int N> __forceinline Value_141311330 ValueOf(const char (&szText)[N]) { return Value_141311330(szText, *szText ? N - 1 : 0); }

// 0x00000001412F6B60
IgrConnection::IgrConnection(Scheduler* pSchedulerIn, void* p18In, Listener* pListenerIn, int nVersion, void* pTransport)
    : pScheduler(pSchedulerIn), p18(p18In), pListener(pListenerIn), pModule(nullptr),
      tServer(Text_141311330("Client.IgrServer.DnsName", 24), ValueOf(g_0000000141713AE0), Text_141311330("", 0), 0x11),
      pRegistry(nullptr), pTimer(nullptr), pTimeout(nullptr), bEnabled(true), p88(nullptr), p90(nullptr)
{
    Connect(nVersion, pTransport);
    pModule = (Module*)sub_00000001413141F0(0x3D6E4199C48BE8E3ULL, pRegistry);
    pModule->Attach(&pModuleVtbl);
    pTimer = pScheduler->Start(Text_141311330("", 0), 10, Function(this));
    if (pRegistry && pModule && bEnabled)
        pListener->OnReady();
}
