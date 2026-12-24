// iblis: std:c++17
// Registers a protobuf service with the transport: its id and names, then each of its messages with the function that
// fills in the message's callbacks.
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

struct ServiceInfo_141327F60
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_141327F60
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141717638[];   // 0x0000000141717638

// The callback a message goes to: a function object in place that carries the service.
struct Callback_141327F60
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_141327F60(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_141327F60()
    {
        Callable_141327F60* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_141327F60*)(nValue & ~1ull) : (Callable_141327F60*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&nValue);
        }
    }
};

struct ITransport_141325B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddService(const ServiceInfo_141327F60& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_0000000141328230(Object_141326A60* pMessage);   // 0x0000000141328230
void sub_00000001413283D0(Object_141326A60* pMessage);   // 0x00000001413283D0
void Start(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141327F60* pCallback);   // 0x0000000141328570
extern char g_0000000141717598[];   // 0x0000000141717598

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_141327F60
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_141325B70* pTransport;       // 0x10

    __forceinline ServiceBase_141327F60(ITransport_141325B70* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)g_0000000141717598;
        pTransport->AddService(ServiceInfo_141327F60{ n, String_1400357E0("leaderboard", 11), String_1400357E0("classic.protocol.v1.leaderboard.Leaderboard", 43), String_1400357E0("", 0), false });
    }
};

struct Service_141327F60 : ServiceBase_141327F60
{
    Service_141327F60(ITransport_141325B70* p);
};

// 0x0000000141327F60
Service_141327F60::Service_141327F60(ITransport_141325B70* p) : ServiceBase_141327F60(p, 0xB62A8A1)
{
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x7B9DAA7C, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GetLeaderboardIds", 17));
        sub_0000000141328230((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x4B1C3B85, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GetServerTime", 13));
        sub_00000001413283D0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xA723D9AC, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SetSeasonInfo", 13));
        Start(&tMessage, pTransport, &(Callback_141327F60&)Callback_141327F60(g_0000000141717638, this));
        pTransport->AddHandler(tMessage);
    }
}
