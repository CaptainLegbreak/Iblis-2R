// iblis: std:c++17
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

struct ServiceInfo_1413AE490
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
    virtual void AddService(const ServiceInfo_1413AE490& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_0000000141419FB0(Object_1413B4DE0* pMessage);   // 0x0000000141419FB0

extern const char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_00000001418036E0[];   // 0x00000001418036E0
extern const char g_0000000141803728[];   // 0x0000000141803728
// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413AE490
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable stores
    unsigned int nId;                       // 0x08
    ITransport_1413B3EE0* pTransport;       // 0x10

    __forceinline ServiceBase_1413AE490(ITransport_1413B3EE0* p, unsigned int n) : pVtbl(g_000000014171B3F0)
    {
        nId = n;
        Attach(p);
        pTransport->AddService(ServiceInfo_1413AE490{ n, String_140035890("igr", 3), String_140035890("classic.protocol.v1.igr.IGR", 27), String_140035890("", 0), false });
    }
    __forceinline void Attach(ITransport_1413B3EE0* p) { pTransport = p; }
};
// The service of the internet cafes.
struct Service_1413AE490 : ServiceBase_1413AE490
{
    __forceinline Service_1413AE490(ITransport_1413B3EE0* p) : ServiceBase_1413AE490(p, 0xC1641EC3)
    {
        {
            unsigned int nService = nId;
            Owner_1413B3150 tMessage(nService, 0xFDBFCB50, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("CreateAuroraAccount", 19));
            sub_0000000141419FB0((Object_1413B4DE0*)&tMessage);
            pTransport->AddRequest(tMessage);
        }
    }
};
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_1413AE490
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_1413AE490() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Listeners_1413AE490
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_1413AE490 tTable;                 // 0x10

    __forceinline Listeners_1413AE490() : p08(nullptr) { pVtbl = g_00000001418036E0; }
};
struct Part_1413AE490;
struct Owner_1413AE490
{
    void* pUnknown00;                       // 0x00
    void* pPart;                            // 0x08
};
// Stands in for the compiler's vtable store: the object's own table is in place before its members are constructed.
struct NamedService_1413AE490 : Service_1413AE490
{
    __forceinline NamedService_1413AE490(ITransport_1413B3EE0* p) : Service_1413AE490(p) { pVtbl = g_0000000141803728; }
};
struct Object_1413AE490 : NamedService_1413AE490
{
    void* pOwner;                           // 0x18
    ITransport_1413B3EE0* pSender;          // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    Listeners_1413AE490 tListeners;         // 0x40
    bool b70;                               // 0x70

    __forceinline Object_1413AE490(ITransport_1413B3EE0* pTransport, void* pPart, void* p3, void* p4, void* p5)
        : NamedService_1413AE490(pTransport), pOwner(pPart ? pPart : nullptr), pSender(pTransport), p28(p3), p30(p4), p38(p5), b70(false)
    {
    }
};
extern const char g_00000001417320F0[];   // 0x00000001417320F0
// The make_shared control block: counts, then the service in place.
struct RefCount_1413AE490
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount_1413AE490()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
    }
};
struct Counted_1413AE490 : RefCount_1413AE490
{
    Object_1413AE490 tObject;               // 0x10

    Counted_1413AE490(ITransport_1413B3EE0* pTransport, Owner_1413AE490& tOwner, void* p3, void* p4, void* p5);
};

// Makes the service, which announces itself and its request to the transport.
// 0x00000001413AE490
Counted_1413AE490::Counted_1413AE490(ITransport_1413B3EE0* pTransport, Owner_1413AE490& tOwner, void* p3, void* p4, void* p5)
    : tObject(pTransport, &tOwner.pPart, p3, p4, p5)
{
}
