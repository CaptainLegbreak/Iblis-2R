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

    __forceinline Text_1413A0190() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_00000001417FED80[];   // 0x00000001417FED80
extern const char g_00000001417FEDF8[];   // 0x00000001417FEDF8

struct Transport;
struct Executor;
struct Service
{
    void* p00;                              // 0x00
    char aName[8];                          // 0x08
};

// Stand in for the compiler's vtable stores.
struct AgentClientBase
{
    const void* pVtbl;                      // 0x00
    void* pName;                            // 0x08
    Transport* pTransport;                  // 0x10
    Executor* pExecutor;                    // 0x18

    __forceinline AgentClientBase(void* pNameIn, Transport* pTransportIn, Executor* pExecutorIn)
        : pVtbl(g_00000001417FED80), pName(pNameIn), pTransport(pTransportIn), pExecutor(pExecutorIn) {}
};
// What waits for an answer, by number.
struct Pending
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_1413A0190 tTable;                 // 0x10
    bool b30;                               // 0x30

    __forceinline Pending() : pVtbl(g_00000001417FEDF8), p08(nullptr), b30(false) {}
};
// Talks to the update agent that runs beside the game.
struct AgentClient : AgentClientBase
{
    Pending tPending;                       // 0x20
    Queue_1413A0190 tQueue;                 // 0x58
    Text_1413A0190 tSession;                // 0x80
    ConfigVar_1413A0190 tTimeout;           // 0xA8
    Queue_1413A0190 tRequests;              // 0xB8

    __forceinline AgentClient(void* pNameIn, Transport* pTransportIn, Executor* pExecutorIn)
        : AgentClientBase(pNameIn, pTransportIn, pExecutorIn),
          tTimeout(Text_1413A0190("Client.Agent.Timeout", 20), 60u, Text_1413A0190("Timeout (seconds) for agent request", 35), 0x11)
    {
    }
};
struct AgentCounts : Counts
{
    __forceinline AgentCounts() { pVtbl = g_00000001417320F0; }
};
struct AgentHolder : AgentCounts
{
    union { AgentClient tObject; };         // 0x10

    __forceinline AgentHolder(void* pName, Transport* pTransport, Executor* pExecutor) : tObject(pName, pTransport, pExecutor) {}
    ~AgentHolder();
};
struct SharedAgent
{
    AgentClient* pObject;                   // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline SharedAgent(AgentHolder* p) : pObject(&p->tObject), pCounts(p) {}
    SharedAgent(const SharedAgent& t);
};

// Makes the client of the update agent.
// 0x000000014131B160
SharedAgent sub_000000014131B160(Service* pService, Transport* pTransport, Executor* pExecutor)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(AgentHolder), 16);
    return SharedAgent(pMemory ? new (pMemory) AgentHolder(pService->aName, pTransport, pExecutor) : nullptr);
}
