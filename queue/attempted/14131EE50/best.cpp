// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, the top bit is set while the text is in aBuffer
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct ServiceInfo_14131EE50
{
    unsigned int nId;                       // 0x00
    String_1400357E0 tName;                 // 0x08
    String_1400357E0 tFullName;             // 0x30
    String_1400357E0 tUnknown58;            // 0x58
    bool bUnknown80;                        // 0x80
};

struct Object_1412CCED0;
struct Object_141326A60;
void sub_00000001412CCED0(Object_1412CCED0* pThis);   // 0x00000001412CCED0
struct Slice_141324DE0
{
    const char* text;
    unsigned long long length;
};
struct Owner_141324DE0
{
    unsigned int first;                     // 0x00
    unsigned int second;                    // 0x04
    char aUnknown08[0x120];

    Owner_141324DE0(unsigned int nService, unsigned int nMethod, const Slice_141324DE0* pName);   // 0x0000000141324DE0
    ~Owner_141324DE0() { sub_00000001412CCED0((Object_1412CCED0*)this); }
};

struct ITransport_141325B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddService(const ServiceInfo_14131EE50& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_000000014138B190(Object_141326A60* pMessage);   // 0x000000014138B190

extern const char g_000000014162FB10[];   // 0x000000014162FB10
extern const char g_00000001417167F0[];   // 0x00000001417167F0
extern const char g_00000001417167D8[];   // 0x00000001417167D8
// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_14131EE50
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable stores
    unsigned int nId;                       // 0x08
    ITransport_141325B70* pTransport;       // 0x10

    __forceinline ServiceBase_14131EE50(ITransport_141325B70* p, unsigned int n) : pVtbl(g_000000014162FB10)
    {
        nId = n;
        Attach(p);
        pTransport->AddService(ServiceInfo_14131EE50{ n, String_1400357E0("igr", 3), String_1400357E0("classic.protocol.v1.igr.IGR", 27), String_1400357E0("", 0), false });
    }
    __forceinline void Attach(ITransport_141325B70* p) { pTransport = p; }
};
// The service of the internet cafes.
struct Service_14131EE50 : ServiceBase_14131EE50
{
    __forceinline Service_14131EE50(ITransport_141325B70* p) : ServiceBase_14131EE50(p, 0xC1641EC3)
    {
        {
            unsigned int nService = nId;
            Owner_141324DE0 tMessage(nService, 0xFDBFCB50, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("CreateAuroraAccount", 19));
            sub_000000014138B190((Object_141326A60*)&tMessage);
            pTransport->AddRequest(tMessage);
        }
    }
};
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_14131EE50
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_14131EE50() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Listeners_14131EE50
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_14131EE50 tTable;                 // 0x10

    __forceinline Listeners_14131EE50() : p08(nullptr) { pVtbl = g_00000001417167F0; }
};
struct Part_14131EE50;
struct Owner_14131EE50
{
    void* pUnknown00;                       // 0x00
    void* pPart;                            // 0x08
};
// Stands in for the compiler's vtable store: the object's own table is in place before its members are constructed.
struct NamedService_14131EE50 : Service_14131EE50
{
    __forceinline NamedService_14131EE50(ITransport_141325B70* p) : Service_14131EE50(p) { pVtbl = g_00000001417167D8; }
};
struct Object_14131EE50 : NamedService_14131EE50
{
    void* pOwner;                           // 0x18
    ITransport_141325B70* pSender;          // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    Listeners_14131EE50 tListeners;         // 0x40
    bool b70;                               // 0x70

    __forceinline Object_14131EE50(ITransport_141325B70* pTransport, void* pPart, void* p3, void* p4, void* p5)
        : NamedService_14131EE50(pTransport), pOwner(pPart ? pPart : nullptr), pSender(pTransport), p28(p3), p30(p4), p38(p5), b70(false)
    {
    }
};
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
// The make_shared control block: counts, then the service in place.
struct RefCount_14131EE50
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount_14131EE50()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
    }
};
struct Counted_14131EE50 : RefCount_14131EE50
{
    Object_14131EE50 tObject;               // 0x10

    Counted_14131EE50(ITransport_141325B70* pTransport, Owner_14131EE50& tOwner, void* p3, void* p4, void* p5);
};

// Makes the service, which announces itself and its request to the transport.
// 0x000000014131EE50
Counted_14131EE50::Counted_14131EE50(ITransport_141325B70* pTransport, Owner_14131EE50& tOwner, void* p3, void* p4, void* p5)
    : tObject(pTransport, &tOwner.pPart, p3, p4, p5)
{
}
