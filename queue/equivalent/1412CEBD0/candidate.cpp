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
    void sub_000000014129A550(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A550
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
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned short& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A550(tName, tDescription, nDefault, nFlags, this);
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

    __forceinline Queue_141311330() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    __forceinline IPayload_14007FF80* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this; }
};
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses
struct PayloadSlot_141095C00
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = ((Slot_14007FF80*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
// The same function where the original has it inline.
__forceinline void Swap(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther)
{
    PayloadSlot_141095C00 temp;
    temp.nValue = 1;
    sub_000000014007FF80(&temp.nValue, &pThis->nValue);
    pThis->Clear();
    sub_000000014007FF80(&pThis->nValue, &pOther->nValue);
    pOther->Clear();
    sub_000000014007FF80(&pOther->nValue, &temp.nValue);
    temp.Clear();
}

// Stand in for the compiler's vtable stores, and for the tables of the function objects.
extern void* g_000000014170D410[];   // 0x000000014170D410
extern void* g_000000014170D4D8[];   // 0x000000014170D4D8
extern void* g_000000014170D478[];   // 0x000000014170D478
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct WebsocketRpcClient;
struct MemberCall : PayloadSlot_141095C00
{
    __forceinline MemberCall(void** pTable, WebsocketRpcClient* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(WebsocketRpcClient**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Ref_141298AF0;
struct View_141298AF0;
Ref_141298AF0* sub_0000000141298AF0(Ref_141298AF0* pResult, const View_141298AF0* pName, void* pUnused, void* pParent);   // 0x0000000141298AF0
// A counter among the statistics.
struct Counter
{
    void* pState;                           // 0x00
    void* pCounts;                          // 0x08

    __forceinline Counter(const Text_141311330& tName, const Text_141311330& tDescription) { sub_0000000141298AF0((Ref_141298AF0*)this, (const View_141298AF0*)&tName, 0, (void*)&tDescription); }
};
struct SharedInt_1401405C0
{
    int* pValue;                            // 0x00
    void* pBlock;                           // 0x08

    SharedInt_1401405C0(const SharedInt_1401405C0&);
};
SharedInt_1401405C0 sub_00000001401405C0();   // 0x00000001401405C0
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
    virtual void* AddTimer(const Text_141311330& tName, unsigned int nMilliseconds, const MemberCall& tCall);   // +0x18
};
struct Rpc_1412C7410
{
    virtual void Slot0();
    char aData[0x128];                      // 0x08

    Rpc_1412C7410(void* pA, void* pB, void* pC);   // 0x00000001412C7410
};
// Names the connection in the log.
struct LogName
{
    const void* pVtbl;                      // 0x00

    __forceinline LogName() : pVtbl(g_000000014170D410) {}
};
struct WebsocketRpcClient : Rpc_1412C7410
{
    virtual void Slot0() override;   // 0x0000000141294E40
    virtual void Slot1();   // 0x00000001412C76B0
    virtual void Slot2();   // 0x00000001412C7BD0
    virtual void Slot3();   // 0x00000001412C7D70
    virtual void Slot4();   // 0x00000001412C7E20
    virtual void Slot5();   // 0x00000001412C8070
    virtual void Slot6();   // 0x0000000140063C80
    virtual void Slot7();   // 0x0000000140063C80
    virtual void Slot8();   // 0x00000001412C8440
    virtual void Slot9();   // 0x0000000140063C80
    virtual void Slot10();   // 0x00000001412884D0
    virtual void Slot11();   // 0x00000001412C83D0
    virtual void Slot12();   // 0x00000001412C8410
    virtual void Slot13();   // 0x0000000140A76EB0
    virtual void Slot14();   // 0x0000000140A76E90
    virtual void Slot15();   // 0x00000001412CF690
    virtual void Slot16();   // 0x00000001412CF5C0
    virtual void Slot17();   // 0x00000001412863D0
    virtual void Slot18();   // 0x00000001412D06B0
    virtual void Slot19();   // 0x00000001412CAC40
    virtual void Slot20();   // 0x00000001412D0740
    virtual void Slot21();   // 0x00000001400979B0
    virtual void Slot22();   // 0x00000001414E0E0C
    Text_141311330 t130;                    // 0x130
    Text_141311330 t158;                    // 0x158
    Shared t180;                            // 0x180
    void* p190;                             // 0x190
    IScheduler* pScheduler;                 // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    LogName tLogName;                       // 0x1B0
    Text_141311330 tName;                   // 0x1B8
    bool b1E0;                              // 0x1E0
    Shared t1E8;                            // 0x1E8
    ConfigVar_141311330 tReconnectTimeout;  // 0x1F8
    ConfigVar_141311330 tConnectTimeout;    // 0x208
    Counter tSendCount;                     // 0x218
    Counter tRecvCount;                     // 0x228
    Counter tErrorCount;                    // 0x238
    Counter tConnectCount;                  // 0x248
    Counter tClosedCount;                   // 0x258
    Counter tReconnectCount;                // 0x268
    Table_141311330 t278;                   // 0x278
    int n298;                               // 0x298
    Queue_141311330 t2A0;                   // 0x2A0
    void* pPollTimer;                       // 0x2C8
    void* pSecondTimer;                     // 0x2D0
    void* p2D8;                             // 0x2D8
    int n2E0;                               // 0x2E0
    SharedInt_1401405C0 tAlive;             // 0x2E8

    WebsocketRpcClient(void* a190, IScheduler* pTheScheduler, void* a1A0, void* pA, void* pB, void* a1A8, const Text_141311330& tTheName);
};

// Sets up a client for RPC over a web socket: its settings, its statistics, and the two timers it works from.
// 0x00000001412CEBD0
WebsocketRpcClient::WebsocketRpcClient(void* a190, IScheduler* pTheScheduler, void* a1A0, void* pA, void* pB, void* a1A8, const Text_141311330& tTheName)
    : Rpc_1412C7410(pA, pB, &tLogName), p190(a190), pScheduler(pTheScheduler), p1A0(a1A0), p1A8(a1A8), tLogName(), tName(tTheName), b1E0(false),
      tReconnectTimeout(Text_141311330("WebSocket.Rpc.ReconnectTimeout", 30), 3000u, Text_141311330("How long to wait before trying to reconnect", 43), 0x11),
      tConnectTimeout(Text_141311330("WebSocket.Rpc.ConnectTimeout", 28), 10000u, Text_141311330("How long to wait before aborting a connection", 45), 0x11),
      tSendCount(Text_141311330("Stats.WebSocket.Rpc.SendCount", 29), Text_141311330(g_0000000141568C30, 0)),
      tRecvCount(Text_141311330("Stats.WebSocket.Rpc.RecvCount", 29), Text_141311330(g_0000000141568C30, 0)),
      tErrorCount(Text_141311330("Stats.WebSocket.Rpc.ErrorCount", 30), Text_141311330(g_0000000141568C30, 0)),
      tConnectCount(Text_141311330("Stats.WebSocket.Rpc.ConnectCount", 32), Text_141311330(g_0000000141568C30, 0)),
      tClosedCount(Text_141311330("Stats.WebSocket.Rpc.ClosedCount", 31), Text_141311330(g_0000000141568C30, 0)),
      tReconnectCount(Text_141311330("Stats.WebSocket.Rpc.ReconnectCount", 34), Text_141311330(g_0000000141568C30, 0)),
      n298(0), pPollTimer(nullptr), pSecondTimer(nullptr), p2D8(nullptr), n2E0(0), tAlive(sub_00000001401405C0())
{
    pPollTimer = pScheduler->AddTimer(Text_141311330("WebsocketRpcClient", 18), 10, MemberCall(g_000000014170D4D8, this));
    pSecondTimer = pScheduler->AddTimer(Text_141311330("WebsocketRpcClient", 18), 1000, MemberCall(g_000000014170D478, this));
}
