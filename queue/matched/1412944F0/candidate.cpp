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

struct ServiceInfo_1412944F0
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
    virtual void AddService(const ServiceInfo_1412944F0& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_0000000141364570(Object_141326A60* pMessage);   // 0x0000000141364570

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1412944F0
{
    unsigned int nId;                       // 0x00
    ITransport_141325B70* pTransport;       // 0x08

    __forceinline ServiceBase_1412944F0(ITransport_141325B70* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_1412944F0{ n, String_1400357E0("friendinfo", 10), String_1400357E0("classic.protocol.external.v1.friend_info.FriendInfo", 51), String_1400357E0("", 0), false });
    }
};

struct Service_1412944F0 : ServiceBase_1412944F0
{
    __forceinline Service_1412944F0(ITransport_141325B70* p) : ServiceBase_1412944F0(p, 0x2755481F)
    {
        {
            unsigned int nService = nId;
            Owner_141324DE0 tMessage(nService, 0x824D9B35, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ReqFriendInfo", 13));
            sub_0000000141364570((Object_141326A60*)&tMessage);
            pTransport->AddRequest(tMessage);
        }
    }
};

// The service with the owner's part it reports to.
struct OwnedService_1412944F0 : Service_1412944F0
{
    void* pUnknown10;                       // 0x10
    void* pOwner;                           // 0x18

    __forceinline OwnedService_1412944F0(ITransport_141325B70* p, void* pOwnerPart) : Service_1412944F0(p), pUnknown10(nullptr), pOwner(pOwnerPart ? pOwnerPart : nullptr) {}
};

extern const char g_0000000141709908[];   // 0x0000000141709908
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the service in place.
struct RefCount_1412944F0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount_1412944F0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141709908;
    }
};
struct RefCountObj_1412944F0 : RefCount_1412944F0
{
    OwnedService_1412944F0 tObject;         // 0x10

    __forceinline RefCountObj_1412944F0(ITransport_141325B70* p, void* pOwnerPart)
        : tObject(p, pOwnerPart)
    {
    }
};
struct SharedPtr_1412944F0
{
    OwnedService_1412944F0* pObject;             // 0x00
    RefCountObj_1412944F0* pRep;            // 0x08

    SharedPtr_1412944F0(RefCountObj_1412944F0* p)
    {
        pRep = p;
        pObject = &p->tObject;
    }
};
struct Owner_1412944F0
{
    void* pUnknown00;                       // 0x00
    void* pPart;                            // 0x08
};

// 0x00000001412944F0
SharedPtr_1412944F0 sub_00000001412944F0(ITransport_141325B70* pTransport, Owner_1412944F0* pOwner)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_1412944F0), 0x10);
    RefCountObj_1412944F0* pRep = pMemory ? ::new (pMemory) RefCountObj_1412944F0(pTransport, &pOwner->pPart) : nullptr;
    return SharedPtr_1412944F0(pRep);
}
