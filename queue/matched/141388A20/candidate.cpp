// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct Map_141388A20
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_141388A20() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct ITransport_1413B3EE0;
struct Service_141418270
{
    unsigned int nId;                       // 0x00
    ITransport_1413B3EE0* pTransport;       // 0x08

    Service_141418270(ITransport_1413B3EE0* p);   // 0x0000000141418270
};
struct Server_1413A5020
{
    char a000[0x1E8];                       // 0x000

    Server_1413A5020(void* pTheLoop, void* p2, void* p3);   // 0x00000001413A5020
};
struct InsertResult_141313A70
{
    void* apIt[3];                          // 0x00
    bool bInserted;                         // 0x18
};
struct Set_141313A70
{
    // noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
    __declspec(noalias) InsertResult_141313A70 sub_0000000141313A70(const unsigned long long& nKeyRef);   // 0x0000000141313A70
};
struct Lock_141388A20
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141388A20
{
    Lock_141388A20* p;                              // 0x00

    Guard_141388A20(Lock_141388A20* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141388A20() { p->Leave(); }
};
struct Registry_141388A20
{
    char a00[0x20];
    Lock_141388A20* pLock;                          // 0x20
    char a28[0x78 - 0x28];
    Set_141313A70 tListeners;               // 0x78

    void Add(void* pListener)
    {
        unsigned long long nKey = reinterpret_cast<unsigned long long>(pListener);
        Guard_141388A20 tGuard(pLock);
        tListeners.sub_0000000141313A70(nKey);
    }
};
extern const char g_0000000141731698[];   // 0x0000000141731698
extern const char g_0000000141801F58[];   // 0x0000000141801F58
extern const char g_00000001418021A8[];   // 0x00000001418021A8
extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141802098[];   // 0x0000000141802098
extern const char g_00000001418028E8[];   // 0x00000001418028E8
extern const char g_0000000141801FE8[];   // 0x0000000141801FE8

struct State_141388A20
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    State_141388A20() : pVtbl(g_0000000141802098), p08(nullptr), p10(nullptr), p18(nullptr) {}
};
struct Counts_141388A20
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    Counts_141388A20() : nUses(1), nWeaks(1) {}
};
struct BlockBase_141388A20 : Counts_141388A20
{
    BlockBase_141388A20() { pVtbl = g_00000001417320F0; }
};
struct StateBlock_141388A20 : BlockBase_141388A20
{
    State_141388A20 tState;                         // 0x10
};
struct Shared_141388A20
{
    State_141388A20* pObject;                       // 0x00
    Counts_141388A20* pRep;                         // 0x08

    void Set(StateBlock_141388A20* p) { pObject = &p->tState; pRep = p; }
};
// operator new with the current allocator already read
inline void* operator new(size_t nSize, IAllocator_415AEB00* pAllocator) noexcept
{
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    return pAllocator->Allocate(nSize, 16);
}
struct Handler_141388A20
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    State_141388A20* p18;                           // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50

    Handler_141388A20(void* pA, void* pB, State_141388A20* pC, void* pD)
        : pVtbl(g_00000001418028E8), p08(pA), p10(pB), p18(pC), p20(pD), p28(nullptr), p30(nullptr), p38(nullptr), p40(nullptr), p48(nullptr), p50(nullptr)
    {
    }
};
struct Table_141388A20
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Map_141388A20 tMap;                             // 0x10

    Table_141388A20() : p08(nullptr) { pVtbl = g_0000000141801FE8; }
};
struct Base_141388A20
{
    const void* pVtbl;                      // 0x00

    Base_141388A20() : pVtbl(g_0000000141731698) {}
};
struct WebApi_141388A20
{
    const void* pVtbl;                      // 0x00
    Service_141418270 tService;             // 0x08

    WebApi_141388A20(ITransport_1413B3EE0* p) : tService(p) {}
};
struct Head_141388A20 : Base_141388A20, WebApi_141388A20
{
    void* p20;                              // 0x20
    Registry_141388A20* pRegistry;                  // 0x28
    void* pLoop;                            // 0x30
    Shared_141388A20 tState;                        // 0x38

    Head_141388A20(ITransport_1413B3EE0* p, void* p1, Registry_141388A20* pTheRegistry, void* pTheLoop) : WebApi_141388A20(p)
    {
        // read ahead of the stores: the original link knew that they leave the global alone (the place is inferred)
        IAllocator_415AEB00* pAllocator = g_pAllocator;
        Base_141388A20::pVtbl = g_0000000141801F58;
        WebApi_141388A20::pVtbl = g_00000001418021A8;
        p20 = p1;
        pRegistry = pTheRegistry;
        pLoop = pTheLoop;
        tState.Set(new (pAllocator) StateBlock_141388A20);
    }
};
struct Api_141388A20 : Head_141388A20
{
    Handler_141388A20 tHandler;                     // 0x48
    Server_1413A5020 tServer;               // 0x0A0
    Table_141388A20 tTable;                         // 0x288
    bool b2B8;                              // 0x2B8
    bool b2B9;                              // 0x2B9
    Map_141388A20 tMap2C0;                          // 0x2C0
    Map_141388A20 tMap2E0;                          // 0x2E0
    Map_141388A20 tMap300;                          // 0x300
    Map_141388A20 tMap320;                          // 0x320

    Api_141388A20(ITransport_1413B3EE0* pTransport, void* p1, Registry_141388A20* pTheRegistry, void* pTheLoop, void* p2, void* p3);
};

// 0x0000000141388A20
Api_141388A20::Api_141388A20(ITransport_1413B3EE0* pTransport, void* p1, Registry_141388A20* pTheRegistry, void* pTheLoop, void* p2, void* p3)
    : Head_141388A20(pTransport, p1, pTheRegistry, pTheLoop), tHandler(pLoop, p2, tState.pObject, p3),
      tServer(pLoop, p2, &tHandler), b2B8(false), b2B9(false)
{
    pRegistry->Add(static_cast<WebApi_141388A20*>(this));
}
