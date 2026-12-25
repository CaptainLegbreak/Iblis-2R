extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Stand in for the compiler's vtable stores.
extern void* g_000000014169E9E8[];   // 0x000000014169E9E8
// iblis: differs the others declare it as char[], this function needs the members
extern void* g_0000000141713598[];   // 0x0000000141713598
extern void* g_0000000141713510[];   // 0x0000000141713510
extern char g_000000014164B0D0[];   // 0x000000014164B0D0

struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct Shared
{
    void* pObject;                          // 0x00
    RefCount* pRefCount;                    // 0x08

    __forceinline ~Shared()
    {
        RefCount* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline ~Text()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct Element_1412F4300 { char a00[0xA0]; };
void sub_00000001412F4300(Element_1412F4300* pFirst, Element_1412F4300* pLast);   // 0x00000001412F4300
struct Vector
{
    Element_1412F4300* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the memory is not owned

    __forceinline ~Vector()
    {
        sub_00000001412F4300(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            Element_1412F4300* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Table
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18
};
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Map_140B8F7D0;
void sub_0000000140B8F7D0(Map_140B8F7D0* pMap);   // 0x0000000140B8F7D0
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Table_1412F3B30;
void sub_00000001412F3B30(Table_1412F3B30* pThis);   // 0x00000001412F3B30
struct Table360 : Table { __forceinline ~Table360() { sub_0000000140084B00((Map_140084B00*)this); } };
struct Table380 : Table { __forceinline ~Table380() { sub_0000000140B8F7D0((Map_140B8F7D0*)this); } };
struct Table3A0 : Table { __forceinline ~Table3A0() { sub_0000000140063F50((Map_140063F50*)this); } };
struct Table400 : Table { __forceinline ~Table400() { sub_00000001412F3B30((Table_1412F3B30*)this); } };

struct Member_14006EFD0
{
    char a00[0x20];

    ~Member_14006EFD0();   // 0x0000000140077120
};
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60
struct ConfigVar
{
    void* pState;                           // 0x00
    void* pCounts;                          // 0x08

    __forceinline ~ConfigVar() { sub_0000000141298C60(reinterpret_cast<Owner_0000000141298C60*>(this)); }
};
struct Object_1412EC470
{
    char a00[0x158];

    ~Object_1412EC470();   // 0x00000001412EC470
};
struct ITransport
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Unregister(unsigned int nId);
};
struct Service
{
    unsigned int nId;                       // 0x00
    ITransport* pTransport;                 // 0x08

    __forceinline ~Service() { pTransport->Unregister(nId); }
};
struct ITimers
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Registry_1412D66C0;
void sub_00000001412D66C0(Registry_1412D66C0* pThis, unsigned long long nKey);   // 0x00000001412D66C0

struct ConnectorBase
{
    void** pVtbl;                           // 0x00

    __forceinline ~ConnectorBase() { pVtbl = (void**)g_000000014164B0D0; }
};
struct Connector : ConnectorBase
{
    void* p08;                              // 0x08
    Member_14006EFD0 tTable;                // 0x10
    bool b30;                               // 0x30
    unsigned long long b38;                 // 0x38
};
struct Session
{
    Shared t00;                             // 0x00
    Shared t10;                             // 0x10
    Shared t20;                             // 0x20
    int n30;                                // 0x30
    Text t38;                               // 0x38
};
struct Address
{
    int nType;                              // 0x00
    unsigned short nPort;                   // 0x04
    unsigned int nAddress;                  // 0x08
    Text tName;                             // 0x10
};
struct Game
{
    int n00;                                // 0x00
    unsigned short n04;                     // 0x04
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    unsigned short n18;                     // 0x18
    unsigned long long a20[6];              // 0x20  0x28: the timers at 0x310, 0x318, 0x320 and 0x328
    Text t50;                               // 0x50
};
struct GameMasterBase
{
    void** pVtbl;                           // 0x00

    __forceinline ~GameMasterBase() { pVtbl = g_000000014169E9E8; }
};
struct IListener
{
    void** pVtbl;                           // 0x00
};
struct GameMasterBases : GameMasterBase, IListener, Service
{
};
// Finds and joins games through the game master.
struct GameMaster : GameMasterBases
{
    void* p20;                              // 0x020
    ITimers* pTimers;                       // 0x028
    void* p30;                              // 0x030
    void* p38;                              // 0x038
    void* p40;                              // 0x040
    void* p48;                              // 0x048
    void* p50;                              // 0x050
    void* p58;                              // 0x058
    Registry_1412D66C0* pDispatcher;        // 0x060
    Object_1412EC470 tRouter;               // 0x068
    ConfigVar tUpnpTimeout;                 // 0x1C0
    ConfigVar tBindAddress;                 // 0x1D0
    ConfigVar tKeepAliveInterval;           // 0x1E0
    ConfigVar tHeaderDelay;                 // 0x1F0
    ConfigVar tRetryCheckLatency;           // 0x200
    Connector tConnector;                   // 0x210
    Session tSession;                       // 0x250
    Address tAddress;                       // 0x2B0
    Game tGame;                             // 0x2E8
    Table360 t360;                          // 0x360
    Table380 t380;                          // 0x380
    Table3A0 t3A0;                          // 0x3A0
    int nState;                             // 0x3C0
    Vector t3C8;                            // 0x3C8
    bool b3E0;                              // 0x3E0
    Shared t3E8;                            // 0x3E8
    void* p3F8;                             // 0x3F8
    Table400 t400;                          // 0x400
    bool b420;                              // 0x420
    bool b421;                              // 0x421

    ~GameMaster();
};

// Stops the timers and the listening, then the members go.
// 0x00000001412EC6A0
GameMaster::~GameMaster()
{
    GameMasterBase::pVtbl = g_0000000141713598;
    IListener::pVtbl = g_0000000141713510;
    pTimers->Cancel(tGame.a20[2]);
    pTimers->Cancel(tGame.a20[3]);
    pTimers->Cancel(tGame.a20[1]);
    pTimers->Cancel(tGame.a20[4]);
    sub_00000001412D66C0(pDispatcher, (unsigned long long)static_cast<IListener*>(this));
}
