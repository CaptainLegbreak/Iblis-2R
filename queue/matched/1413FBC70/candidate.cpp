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

struct ServiceInfo_1413FBC70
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_1413FBC70
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141804538[];   // 0x0000000141804538
extern void* g_0000000141809EB0[];   // 0x0000000141809EB0
extern void* g_000000014180A870[];   // 0x000000014180A870
extern void* g_000000014180A810[];   // 0x000000014180A810

// The callback a message goes to: a function object in place that carries the service.
struct Callback_1413FBC70
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_1413FBC70(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_1413FBC70()
    {
        Callable_1413FBC70* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_1413FBC70*)(nValue & ~1ull) : (Callable_1413FBC70*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&nValue);
        }
    }
};

struct ITransport_1413B3EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddService(const ServiceInfo_1413FBC70& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_00000001413FC460(Object_1413B4DE0* pMessage);   // 0x00000001413FC460
void sub_00000001413FC600(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_1413FBC70* pCallback);   // 0x00000001413FC600
void sub_00000001413FC900(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_1413FBC70* pCallback);   // 0x00000001413FC900
void sub_00000001413FCC00(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_1413FBC70* pCallback);   // 0x00000001413FCC00
void sub_00000001413FCF00(Object_1413B4DE0* pMessage);   // 0x00000001413FCF00
void sub_00000001413FD0A0(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_1413FBC70* pCallback);   // 0x00000001413FD0A0
void sub_00000001413FD3A0(Object_1413B4DE0* pMessage);   // 0x00000001413FD3A0
extern const char g_000000014180A990[];   // 0x000000014180A990

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413FBC70
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_1413B3EE0* pTransport;       // 0x10

    __forceinline ServiceBase_1413FBC70(ITransport_1413B3EE0* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)((char*)g_000000014180A990);
        pTransport->AddService(ServiceInfo_1413FBC70{ n, String_140035890("d2rservicesconnection", 21), String_140035890("classic.protocol.v1.d2r_connection.D2rServicesConnection", 56), String_140035890("", 0), false });
    }
};

struct Service_1413FBC70 : ServiceBase_1413FBC70
{
    Service_1413FBC70(ITransport_1413B3EE0* p);
};

// 0x00000001413FBC70
Service_1413FBC70::Service_1413FBC70(ITransport_1413B3EE0* p) : ServiceBase_1413FBC70(p, 0xEEB6AB22)
{
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xED028F6E, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("AuthSession", 11));
        sub_00000001413FC460((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x6E824A4F, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SessionUpdate", 13));
        sub_00000001413FC600(&tMessage, pTransport, &(Callback_1413FBC70&)Callback_1413FBC70(g_0000000141804538, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xF0652897, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SessionDestroyed", 16));
        sub_00000001413FC900(&tMessage, pTransport, &(Callback_1413FBC70&)Callback_1413FBC70(g_0000000141809EB0, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x4AE685FD, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("CookieUpdate", 12));
        sub_00000001413FCC00(&tMessage, pTransport, &(Callback_1413FBC70&)Callback_1413FBC70(g_000000014180A870, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xF1127FF6, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("Ping", 4));
        sub_00000001413FCF00((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x644B9E5, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("ServerPing", 10));
        sub_00000001413FD0A0(&tMessage, pTransport, &(Callback_1413FBC70&)Callback_1413FBC70(g_000000014180A810, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xA2F2C246, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("UpdateConsoleEntitlements", 25));
        sub_00000001413FD3A0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
