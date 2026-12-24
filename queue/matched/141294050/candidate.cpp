// iblis: std:c++17
// make_shared of a service: allocates the control block with the service inside it and returns the shared pointer.
// The service registers a protobuf service with the transport: its id and names, then each of its messages with the function that
// fills in the message's callbacks.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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

struct ServiceInfo_141294050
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
    virtual void AddService(const ServiceInfo_141294050& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_00000001413626E0(Object_141326A60* pMessage);   // 0x00000001413626E0

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_141294050
{
    unsigned int nId;                       // 0x00
    ITransport_141325B70* pTransport;       // 0x08

    __forceinline ServiceBase_141294050(ITransport_141325B70* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_141294050{ n, String_1400357E0("csreport", 8), String_1400357E0("classic.protocol.external.v1.cs_report.CsReport", 47), String_1400357E0("", 0), false });
    }
};

struct Service_141294050 : ServiceBase_141294050
{
    __forceinline Service_141294050(ITransport_141325B70* p) : ServiceBase_141294050(p, 0x91F9CD03)
    {
        {
            unsigned int nService = nId;
            Owner_141324DE0 tMessage(nService, 0x147F64A6, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ReportPlayer", 12));
            sub_00000001413626E0((Object_141326A60*)&tMessage);
            pTransport->AddRequest(tMessage);
        }
    }
};

// The service with the owner's part it reports to.
struct OwnedService_141294050 : Service_141294050
{
    void* pUnknown10;                       // 0x10
    void* pOwner;                           // 0x18

    __forceinline OwnedService_141294050(ITransport_141325B70* p, void* pOwnerPart) : Service_141294050(p), pUnknown10(nullptr), pOwner(pOwnerPart ? pOwnerPart : nullptr) {}
};

extern const char g_0000000141709908[];   // 0x0000000141709908
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the service in place.
struct RefCount_141294050
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount_141294050()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141709908;
    }
};
struct RefCountObj_141294050 : RefCount_141294050
{
    OwnedService_141294050 tObject;         // 0x10

    __forceinline RefCountObj_141294050(ITransport_141325B70* p, void* pOwnerPart)
        : tObject(p, pOwnerPart)
    {
    }
};
struct SharedPtr_141294050
{
    OwnedService_141294050* pObject;             // 0x00
    RefCountObj_141294050* pRep;            // 0x08

    SharedPtr_141294050(RefCountObj_141294050* p)
    {
        pRep = p;
        pObject = &p->tObject;
    }
};
struct Owner_141294050
{
    void* pUnknown00;                       // 0x00
    void* pPart;                            // 0x08
};

// 0x0000000141294050
SharedPtr_141294050 sub_0000000141294050(ITransport_141325B70* pTransport, Owner_141294050* pOwner)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_141294050), 0x10);
    RefCountObj_141294050* pRep = pMemory ? ::new (pMemory) RefCountObj_141294050(pTransport, &pOwner->pPart) : nullptr;
    return SharedPtr_141294050(pRep);
}
