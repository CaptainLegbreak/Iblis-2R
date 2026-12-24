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
    void sub_0000000141320B00(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320B00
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
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned short& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320B00(tName, tDescription, nDefault, nFlags, this);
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

    __forceinline Queue_1413A0190() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    __forceinline IPayload_14008F8C0* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this; }
};
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses
struct PayloadSlot_14111A250
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = ((Slot_14008F8C0*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
// The same function where the original has it inline.
__forceinline void Swap(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther)
{
    PayloadSlot_14111A250 temp;
    temp.nValue = 1;
    sub_000000014008F8C0(&temp.nValue, &pThis->nValue);
    pThis->Clear();
    sub_000000014008F8C0(&pThis->nValue, &pOther->nValue);
    pOther->Clear();
    sub_000000014008F8C0(&pOther->nValue, &temp.nValue);
    temp.Clear();
}

// Stand in for the compiler's vtable stores, and for the tables of the function objects.
extern void* g_00000001417FA608[];   // 0x00000001417FA608
extern void* g_00000001417FA700[];   // 0x00000001417FA700
extern void* g_00000001417FA6A0[];   // 0x00000001417FA6A0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct WebsocketRpcClient;
struct MemberCall : PayloadSlot_14111A250
{
    __forceinline MemberCall(void** pTable, WebsocketRpcClient* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(WebsocketRpcClient**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Ref_14131F0A0;
struct View_14131F0A0;
Ref_14131F0A0* sub_000000014131F0A0(Ref_14131F0A0* pResult, const View_14131F0A0* pName, void* pUnused, void* pParent);   // 0x000000014131F0A0
// A counter among the statistics.
struct Counter
{
    void* pState;                           // 0x00
    void* pCounts;                          // 0x08

    __forceinline Counter(const Text_1413A0190& tName, const Text_1413A0190& tDescription) { sub_000000014131F0A0((Ref_14131F0A0*)this, (const View_14131F0A0*)&tName, 0, (void*)&tDescription); }
};
struct SharedInt_14016E820
{
    int* pValue;                            // 0x00
    void* pBlock;                           // 0x08

    SharedInt_14016E820(const SharedInt_14016E820&);
};
SharedInt_14016E820 sub_000000014016E820();   // 0x000000014016E820
struct Shared
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08

    __forceinline Shared() : pObject(nullptr), pCounts(nullptr) {}
};
struct IScheduler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* AddTimer(const Text_1413A0190& tName, unsigned int nMilliseconds, const MemberCall& tCall);   // +0x18
};
struct Rpc_141352AB0
{
    virtual void Slot0();
    char aData[0x128];                      // 0x08

    Rpc_141352AB0(void* pA, void* pB, void* pC);   // 0x0000000141352AB0
};
// Names the connection in the log.
struct LogName
{
    const void* pVtbl;                      // 0x00

    __forceinline LogName() : pVtbl(g_00000001417FA608) {}
};
struct WebsocketRpcClient : Rpc_141352AB0
{
    virtual void Slot0() override;   // 0x000000014131B6A0
    virtual void Slot1();   // 0x0000000141352D50
    virtual void Slot2();   // 0x0000000141353270
    virtual void Slot3();   // 0x0000000141353410
    virtual void Slot4();   // 0x00000001413534C0
    virtual void Slot5();   // 0x0000000141353710
    virtual void Slot6();   // 0x000000014005F410
    virtual void Slot7();   // 0x000000014005F410
    virtual void Slot8();   // 0x0000000141353AE0
    virtual void Slot9();   // 0x000000014005F410
    virtual void Slot10();   // 0x000000014130EAC0
    virtual void Slot11();   // 0x0000000141353A70
    virtual void Slot12();   // 0x0000000141353AB0
    virtual void Slot13();   // 0x0000000140AF0C40
    virtual void Slot14();   // 0x0000000140AF0C20
    virtual void Slot15();   // 0x0000000141350B30
    virtual void Slot16();   // 0x0000000141350A60
    virtual void Slot17();   // 0x000000014130BAC0
    virtual void Slot18();   // 0x0000000141351B70
    virtual void Slot19();   // 0x00000001413562E0
    virtual void Slot20();   // 0x0000000141351CB0
    virtual void Slot21();   // 0x00000001400A8580
    virtual void Slot22();   // 0x000000014156F44C
    Text_1413A0190 t130;                    // 0x130
    Text_1413A0190 t158;                    // 0x158
    Shared t180;                            // 0x180
    void* p190;                             // 0x190
    IScheduler* pScheduler;                 // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    LogName tLogName;                       // 0x1B0
    Text_1413A0190 tName;                   // 0x1B8
    bool b1E0;                              // 0x1E0
    Shared t1E8;                            // 0x1E8
    ConfigVar_1413A0190 tReconnectTimeout;  // 0x1F8
    ConfigVar_1413A0190 tConnectTimeout;    // 0x208
    Counter tSendCount;                     // 0x218
    Counter tRecvCount;                     // 0x228
    Counter tErrorCount;                    // 0x238
    Counter tConnectCount;                  // 0x248
    Counter tClosedCount;                   // 0x258
    Counter tReconnectCount;                // 0x268
    Table_1413A0190 t278;                   // 0x278
    int n298;                               // 0x298
    Queue_1413A0190 t2A0;                   // 0x2A0
    void* pPollTimer;                       // 0x2C8
    void* pSecondTimer;                     // 0x2D0
    void* p2D8;                             // 0x2D8
    int n2E0;                               // 0x2E0
    SharedInt_14016E820 tAlive;             // 0x2E8

    WebsocketRpcClient(void* a190, IScheduler* pTheScheduler, void* a1A0, void* pA, void* pB, void* a1A8, const Text_1413A0190& tTheName);
};

// Sets up a client for RPC over a web socket: its settings, its statistics, and the two timers it works from.
// 0x0000000141350000
WebsocketRpcClient::WebsocketRpcClient(void* a190, IScheduler* pTheScheduler, void* a1A0, void* pA, void* pB, void* a1A8, const Text_1413A0190& tTheName)
    : Rpc_141352AB0(pA, pB, &tLogName), p190(a190), pScheduler(pTheScheduler), p1A0(a1A0), p1A8(a1A8), tLogName(), tName(tTheName), b1E0(false),
      tReconnectTimeout(Text_1413A0190("WebSocket.Rpc.ReconnectTimeout", 30), 3000u, Text_1413A0190("How long to wait before trying to reconnect", 43), 0x11),
      tConnectTimeout(Text_1413A0190("WebSocket.Rpc.ConnectTimeout", 28), 10000u, Text_1413A0190("How long to wait before aborting a connection", 45), 0x11),
      tSendCount(Text_1413A0190("Stats.WebSocket.Rpc.SendCount", 29), Text_1413A0190(g_00000001415F6C40, 0)),
      tRecvCount(Text_1413A0190("Stats.WebSocket.Rpc.RecvCount", 29), Text_1413A0190(g_00000001415F6C40, 0)),
      tErrorCount(Text_1413A0190("Stats.WebSocket.Rpc.ErrorCount", 30), Text_1413A0190(g_00000001415F6C40, 0)),
      tConnectCount(Text_1413A0190("Stats.WebSocket.Rpc.ConnectCount", 32), Text_1413A0190(g_00000001415F6C40, 0)),
      tClosedCount(Text_1413A0190("Stats.WebSocket.Rpc.ClosedCount", 31), Text_1413A0190(g_00000001415F6C40, 0)),
      tReconnectCount(Text_1413A0190("Stats.WebSocket.Rpc.ReconnectCount", 34), Text_1413A0190(g_00000001415F6C40, 0)),
      n298(0), pPollTimer(nullptr), pSecondTimer(nullptr), p2D8(nullptr), n2E0(0), tAlive(sub_000000014016E820())
{
    pPollTimer = pScheduler->AddTimer(Text_1413A0190("WebsocketRpcClient", 18), 10, MemberCall(g_00000001417FA700, this));
    pSecondTimer = pScheduler->AddTimer(Text_1413A0190("WebsocketRpcClient", 18), 1000, MemberCall(g_00000001417FA6A0, this));
}
