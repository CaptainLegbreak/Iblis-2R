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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, the top bit is set while the text is in aBuffer
    char aBuffer[16];                       // 0x18

    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct ServiceInfo_14131AA40
{
    unsigned int nId;                       // 0x00
    String_140035890 tName;                 // 0x08
    String_140035890 tFullName;             // 0x30
    String_140035890 tUnknown58;            // 0x58
    bool bUnknown80;                        // 0x80
};

struct Object_141352000;
struct Object_1413B4DE0;
void sub_0000000141352000(Object_141352000* pThis);   // 0x0000000141352000
struct Slice_1413B3150
{
    const char* text;
    unsigned long long length;
};
struct Owner_1413B3150
{
    unsigned int first;                     // 0x00
    unsigned int second;                    // 0x04
    char aUnknown08[0x120];

    Owner_1413B3150(unsigned int nService, unsigned int nMethod, const Slice_1413B3150* pName);   // 0x00000001413B3150
    ~Owner_1413B3150() { sub_0000000141352000((Object_141352000*)this); }
};

struct ITransport_1413B3EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddService(const ServiceInfo_14131AA40& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_00000001413F33B0(Object_1413B4DE0* pMessage);   // 0x00000001413F33B0

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_14131AA40
{
    unsigned int nId;                       // 0x00
    ITransport_1413B3EE0* pTransport;       // 0x08

    __forceinline ServiceBase_14131AA40(ITransport_1413B3EE0* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_14131AA40{ n, String_140035890("friendinfo", 10), String_140035890("classic.protocol.external.v1.friend_info.FriendInfo", 51), String_140035890("", 0), false });
    }
};

struct Service_14131AA40 : ServiceBase_14131AA40
{
    __forceinline Service_14131AA40(ITransport_1413B3EE0* p) : ServiceBase_14131AA40(p, 0x2755481F)
    {
        {
            unsigned int nService = nId;
            Owner_1413B3150 tMessage(nService, 0x824D9B35, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("ReqFriendInfo", 13));
            sub_00000001413F33B0((Object_1413B4DE0*)&tMessage);
            pTransport->AddRequest(tMessage);
        }
    }
};

// The service with the owner's part it reports to.
struct OwnedService_14131AA40 : Service_14131AA40
{
    void* pUnknown10;                       // 0x10
    void* pOwner;                           // 0x18

    __forceinline OwnedService_14131AA40(ITransport_1413B3EE0* p, void* pOwnerPart) : Service_14131AA40(p), pUnknown10(nullptr), pOwner(pOwnerPart ? pOwnerPart : nullptr) {}
};

extern const char g_00000001417F6F68[];   // 0x00000001417F6F68
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the service in place.
struct RefCount_14131AA40
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount_14131AA40()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417F6F68;
    }
};
struct RefCountObj_14131AA40 : RefCount_14131AA40
{
    OwnedService_14131AA40 tObject;         // 0x10

    __forceinline RefCountObj_14131AA40(ITransport_1413B3EE0* p, void* pOwnerPart)
        : tObject(p, pOwnerPart)
    {
    }
};
struct SharedPtr_14131AA40
{
    OwnedService_14131AA40* pObject;             // 0x00
    RefCountObj_14131AA40* pRep;            // 0x08

    SharedPtr_14131AA40(RefCountObj_14131AA40* p)
    {
        pRep = p;
        pObject = &p->tObject;
    }
};
struct Owner_14131AA40
{
    void* pUnknown00;                       // 0x00
    void* pPart;                            // 0x08
};

// 0x000000014131AA40
SharedPtr_14131AA40 sub_000000014131AA40(ITransport_1413B3EE0* pTransport, Owner_14131AA40* pOwner)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_14131AA40), 0x10);
    RefCountObj_14131AA40* pRep = pMemory ? ::new (pMemory) RefCountObj_14131AA40(pTransport, &pOwner->pPart) : nullptr;
    return SharedPtr_14131AA40(pRep);
}
