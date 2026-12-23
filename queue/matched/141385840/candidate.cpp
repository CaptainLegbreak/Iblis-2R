// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_1413A0190;
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
};

// An open hash table that starts empty.
struct Table_1413A0190
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_1413A0190() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

// A queue that starts empty.
struct Queue_1413A0190
{
    unsigned long long nBlock;              // 0x00
    void* a08[4];                           // 0x08

    __forceinline Queue_1413A0190() { for (int i = 0; i < 4; ++i) a08[i] = nullptr; nBlock = 1; }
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_0000000141800D48[];   // 0x0000000141800D48
struct StartCallback
{
    const void* pVtbl;                      // 0x00
    IgrConnection* pOwner;                  // 0x08

    __forceinline StartCallback(IgrConnection* p) : pVtbl(g_0000000141800D48), pOwner(p) {}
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Timer;
struct Scheduler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Timer* Start(const Text_1413A0190& tName, int nMilliseconds, Function&& tCallback);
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
struct Handler_1413867E0;
Handler_1413867E0* sub_00000001413ADAA0(unsigned long long nHash, void* pRegistry);   // 0x00000001413ADAA0
void sub_0000000141385330();   // 0x0000000141385330
void* sub_00000001413AD450(int nVersion, void* pTransport);   // 0x00000001413AD450
extern const char g_0000000141800DA8[];   // 0x0000000141800DA8
extern const char g_0000000141800DC0[];   // 0x0000000141800DC0

// Stand in for the compiler's vtable stores.
struct ConnectionBase
{
    const void* pVtbl;                      // 0x00
    const void* pModuleVtbl;                // 0x08

    __forceinline ConnectionBase() : pVtbl(g_0000000141800DC0), pModuleVtbl(g_0000000141800DA8) {}
};
// The connection to the server for internet cafes.
struct IgrConnection : ConnectionBase
{
    Scheduler* pScheduler;                  // 0x10
    void* p18;                              // 0x18
    Listener* pListener;                    // 0x20
    Module* pModule;                        // 0x28
    ConfigVar_1413A0190 tServer;            // 0x30
    Queue_1413A0190 tQueue;                 // 0x40
    void* pRegistry;                        // 0x68
    Timer* pTimer;                          // 0x70
    Timer* pTimeout;                        // 0x78
    bool bEnabled;                          // 0x80
    void* p88;                              // 0x88
    void* p90;                              // 0x90

    __forceinline void Connect(const int& nVersion, void* const& pTransport)
    {
        sub_0000000141385330();
        pRegistry = sub_00000001413AD450(nVersion, pTransport);
    }
    IgrConnection(Scheduler* pSchedulerIn, void* p18In, Listener* pListenerIn, int nVersion, void* pTransport);
};

// "wss://connect-igr.classic.blizzard.com"; named, since the original reads its first character
extern const char g_0000000141800CB0[39];   // 0x0000000141800CB0
template <int N> __forceinline Value_1413A0190 ValueOf(const char (&szText)[N]) { return Value_1413A0190(szText, *szText ? N - 1 : 0); }

// 0x0000000141385840
IgrConnection::IgrConnection(Scheduler* pSchedulerIn, void* p18In, Listener* pListenerIn, int nVersion, void* pTransport)
    : pScheduler(pSchedulerIn), p18(p18In), pListener(pListenerIn), pModule(nullptr),
      tServer(Text_1413A0190("Client.IgrServer.DnsName", 24), ValueOf(g_0000000141800CB0), Text_1413A0190("", 0), 0x11),
      pRegistry(nullptr), pTimer(nullptr), pTimeout(nullptr), bEnabled(true), p88(nullptr), p90(nullptr)
{
    Connect(nVersion, pTransport);
    pModule = (Module*)sub_00000001413ADAA0(0x3D6E4199C48BE8E3ULL, pRegistry);
    pModule->Attach(&pModuleVtbl);
    pTimer = pScheduler->Start(Text_1413A0190("", 0), 10, Function(this));
    if (pRegistry && pModule && bEnabled)
        pListener->OnReady();
}
