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
extern void* g_000000014169E9E8[];   // 0x000000014169E9E8
// iblis: differs the others declare it as char[], this function needs the members
extern void* g_0000000141713598[];   // 0x0000000141713598
extern void* g_0000000141713510[];   // 0x0000000141713510
extern void* g_0000000141713788[];   // 0x0000000141713788
extern void* g_00000001417139E0[];   // 0x00000001417139E0
extern void* g_00000001417132E0[];   // 0x00000001417132E0
extern void* g_00000001417139B0[];   // 0x00000001417139B0
extern void* g_0000000141713280[];   // 0x0000000141713280
extern void* g_0000000141713568[];   // 0x0000000141713568
extern void* g_0000000141713538[];   // 0x0000000141713538

struct GameMaster;
// Calls one of the game master client's functions.
struct MemberCall : PayloadSlot_141095C00
{
    __forceinline MemberCall(void** pTable, GameMaster* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(GameMaster**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Router_141311330
{
    PayloadSlot_141095C00 a00[6];           // 0x000
    char aF0[0x158 - 0xF0];

    Router_141311330(void* p);   // 0x0000000141311330

    __forceinline void Set(int n, MemberCall&& tCall) { sub_0000000141095C00(&tCall, &a00[n]); }
    __forceinline void SetInline(int n, MemberCall&& tCall) { Swap(&tCall, &a00[n]); }
};
struct ITransport_141325B70;
struct Service_14137F890
{
    ITransport_141325B70* pTransport;       // 0x00
    unsigned int nId;                       // 0x08

    Service_14137F890(ITransport_141325B70* p);   // 0x000000014137F890
};
struct IMutex
{
    virtual void Slot0();
    virtual void Lock(int nMilliseconds);
    virtual void Unlock();
};
struct Guard
{
    IMutex* const pMutex;

    __forceinline Guard(IMutex* p) : pMutex(p) { pMutex->Lock(0); }
    __forceinline ~Guard() { pMutex->Unlock(); }
};
struct InsertResult_1412ACD30
{
    void* pNode;                            // 0x00
    void* pBucket;                          // 0x08
    bool bInserted;                         // 0x10
};
struct Set_1412ACD30
{
    // noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
    __declspec(noalias) InsertResult_1412ACD30 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};
struct IListener
{
    void** pVtbl;                           // 0x00

    __forceinline IListener() {}
};
// Tells its listeners about the network.
struct Dispatcher
{
    char a00[0x20];
    IMutex* pMutex;                         // 0x20
    char a28[0x80 - 0x28];
    Set_1412ACD30 tListeners;               // 0x80

    __forceinline void Add(void* pItem)
    {
        Guard tGuard(pMutex);
        tListeners.sub_000000014128D4E0(pItem);
    }
};
struct Vector
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Vector() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Shared
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08

    __forceinline Shared() : pObject(nullptr), pCounts(nullptr) {}
};
struct Address
{
    int nType;                              // 0x00
    unsigned short nPort;                   // 0x04
    unsigned int nAddress;                  // 0x08
    Text_141311330 tName;                   // 0x10

    __forceinline Address() : nType(0), nPort(0), nAddress(0) {}
};
// The same table with a flag of its own behind it.
struct FlaggedTable_141311330
{
    Table_141311330 tTable;       // 0x00
    bool b20;                               // 0x20

    __forceinline FlaggedTable_141311330() : b20(false) {}
};
struct Connector
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    FlaggedTable_141311330 tTable;          // 0x10
    bool b38;                               // 0x38
    bool b39;                               // 0x39

    __forceinline Connector() : pVtbl(g_0000000141713788), p08(nullptr), b38(false), b39(false) {}
};
struct Session
{
    Vector t00;                             // 0x00
    Vector t18;                             // 0x18
    int n30;                                // 0x30
    Text_141311330 t38;                     // 0x38

    __forceinline Session() : n30(0) {}
};
struct Game
{
    int n00;                                // 0x00
    unsigned short n04;                     // 0x04
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    unsigned short n18;                     // 0x18
    Vector t20;                             // 0x20
    Shared t38;                             // 0x38
    int n48;                                // 0x48
    Text_141311330 t50;                     // 0x50

    __forceinline Game() : n00(0), n04(0), p08(nullptr), p10(nullptr), n18(0), n48(0) {}
};
struct GameMasterBase
{
    void** pVtbl;                           // 0x00

    __forceinline GameMasterBase() : pVtbl(g_000000014169E9E8) {}
};
struct GameMasterBases : GameMasterBase, IListener, Service_14137F890
{
    __forceinline GameMasterBases(ITransport_141325B70* p) : Service_14137F890(p)
    {
        GameMasterBase::pVtbl = g_0000000141713598;
        IListener::pVtbl = g_0000000141713510;
    }
};
// Finds and joins games through the game master.
struct GameMaster : GameMasterBases
{
    void* p20;                              // 0x020
    void* p28;                              // 0x028
    void* p30;                              // 0x030
    void* p38;                              // 0x038
    void* p40;                              // 0x040
    void* p48;                              // 0x048
    void* p50;                              // 0x050
    void* p58;                              // 0x058
    Dispatcher* pDispatcher;                // 0x060
    Router_141311330 tRouter;               // 0x068
    ConfigVar_141311330 tUpnpTimeout;       // 0x1C0
    ConfigVar_141311330 tBindAddress;       // 0x1D0
    ConfigVar_141311330 tKeepAliveInterval; // 0x1E0
    ConfigVar_141311330 tHeaderDelay;       // 0x1F0
    ConfigVar_141311330 tRetryCheckLatency; // 0x200
    Connector tConnector;                   // 0x210
    Session tSession;                       // 0x250
    Address tAddress;                       // 0x2B0
    Game tGame;                             // 0x2E8
    Table_141311330 t360;                   // 0x360
    Table_141311330 t380;                   // 0x380
    Table_141311330 t3A0;                   // 0x3A0
    int nState;                             // 0x3C0
    Vector t3C8;                            // 0x3C8
    bool b3E0;                              // 0x3E0
    Vector t3E8;                            // 0x3E8
    Table_141311330 t400;                   // 0x400
    bool b420;                              // 0x420
    bool b421;                              // 0x421

    GameMaster(void* a20, ITransport_141325B70* pTransport, void* a28, void* a30, void* a38, void* a40, void* a48, void* a50, void* a58, Dispatcher* pTheDispatcher);
};

// 0x00000001412EBAE0
GameMaster::GameMaster(void* a20, ITransport_141325B70* pTransport, void* a28, void* a30, void* a38, void* a40, void* a48, void* a50, void* a58, Dispatcher* pTheDispatcher)
    : GameMasterBases(pTransport), p20(a20), p28(a28), p30(a30), p38(a38), p40(a40), p48(a48), p50(a50), p58(a58), pDispatcher(pTheDispatcher), tRouter(p58),
      tUpnpTimeout(Text_141311330("Client.GameMaster.UPNPTimeout", 29), 10000u, Text_141311330("", 0), 0x11),
      tBindAddress(Text_141311330("Client.GameMaster.BindAddress", 29), Value_141311330("0.0.0.0", 7), Text_141311330("", 0), 0x11),
      tKeepAliveInterval(Text_141311330("Client.GameMaster.ProxyKeepAliveInterval", 40), 15000u, Text_141311330("", 0), 0x11),
      tHeaderDelay(Text_141311330("Client.GameMaster.ProxyHeaderDelay", 34), 5000u, Text_141311330("", 0), 0x11),
      tRetryCheckLatency(Text_141311330("Client.GameMaster.RetryCheckLatency", 35), (unsigned short)3, Text_141311330("", 0), 0x11),
      nState(3), b3E0(false), b420(false), b421(false)
{
    pDispatcher->Add(static_cast<IListener*>(this));
    tRouter.Set(0, MemberCall(g_00000001417139E0, this));
    tRouter.Set(1, MemberCall(g_00000001417132E0, this));
    tRouter.SetInline(2, MemberCall(g_00000001417139B0, this));
    tRouter.Set(3, MemberCall(g_0000000141713280, this));
    tRouter.Set(4, MemberCall(g_0000000141713568, this));
    tRouter.SetInline(5, MemberCall(g_0000000141713538, this));
}
