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

struct ServiceInfo_14136CE70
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

struct Callable_14136CE70
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141717638[];   // 0x0000000141717638
extern void* g_000000014171CFF0[];   // 0x000000014171CFF0
extern void* g_000000014171DA80[];   // 0x000000014171DA80
extern void* g_000000014171DAB0[];   // 0x000000014171DAB0

// The callback a message goes to: a function object in place that carries the service.
struct Callback_14136CE70
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_14136CE70(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_14136CE70()
    {
        Callable_14136CE70* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_14136CE70*)(nValue & ~1ull) : (Callable_14136CE70*)this;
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
    virtual void AddService(const ServiceInfo_14136CE70& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_000000014136D660(Object_141326A60* pMessage);   // 0x000000014136D660
void sub_000000014136D800(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_14136CE70* pCallback);   // 0x000000014136D800
void sub_000000014136DB00(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_14136CE70* pCallback);   // 0x000000014136DB00
void sub_000000014136DE00(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_14136CE70* pCallback);   // 0x000000014136DE00
void sub_000000014136E100(Object_141326A60* pMessage);   // 0x000000014136E100
void sub_000000014136E2A0(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_14136CE70* pCallback);   // 0x000000014136E2A0
void sub_000000014136E5A0(Object_141326A60* pMessage);   // 0x000000014136E5A0
extern const char g_000000014171DA28[];   // 0x000000014171DA28

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_14136CE70
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_141325B70* pTransport;       // 0x10

    __forceinline ServiceBase_14136CE70(ITransport_141325B70* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)((char*)g_000000014171DA28);
        pTransport->AddService(ServiceInfo_14136CE70{ n, String_1400357E0("d2rservicesconnection", 21), String_1400357E0("classic.protocol.v1.d2r_connection.D2rServicesConnection", 56), String_1400357E0("", 0), false });
    }
};

struct Service_14136CE70 : ServiceBase_14136CE70
{
    Service_14136CE70(ITransport_141325B70* p);
};

// 0x000000014136CE70
Service_14136CE70::Service_14136CE70(ITransport_141325B70* p) : ServiceBase_14136CE70(p, 0xEEB6AB22)
{
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xED028F6E, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("AuthSession", 11));
        sub_000000014136D660((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x6E824A4F, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SessionUpdate", 13));
        sub_000000014136D800(&tMessage, pTransport, &(Callback_14136CE70&)Callback_14136CE70(g_0000000141717638, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xF0652897, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SessionDestroyed", 16));
        sub_000000014136DB00(&tMessage, pTransport, &(Callback_14136CE70&)Callback_14136CE70(g_000000014171CFF0, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x4AE685FD, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("CookieUpdate", 12));
        sub_000000014136DE00(&tMessage, pTransport, &(Callback_14136CE70&)Callback_14136CE70(g_000000014171DA80, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xF1127FF6, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("Ping", 4));
        sub_000000014136E100((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x644B9E5, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ServerPing", 10));
        sub_000000014136E2A0(&tMessage, pTransport, &(Callback_14136CE70&)Callback_14136CE70(g_000000014171DAB0, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xA2F2C246, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("UpdateConsoleEntitlements", 25));
        sub_000000014136E5A0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
