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

struct ServiceInfo_1413F77E0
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

struct Callable_1413F77E0
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141804538[];   // 0x0000000141804538
extern void* g_0000000141809EB0[];   // 0x0000000141809EB0

// The callback a message goes to: a function object in place that carries the service.
struct Callback_1413F77E0
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_1413F77E0(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_1413F77E0()
    {
        Callable_1413F77E0* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_1413F77E0*)(nValue & ~1ull) : (Callable_1413F77E0*)this;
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
    virtual void AddService(const ServiceInfo_1413F77E0& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_00000001413F7A80(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_1413F77E0* pCallback);   // 0x00000001413F7A80
void sub_00000001413F7D80(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_1413F77E0* pCallback);   // 0x00000001413F7D80
extern char g_0000000141809EE0[];   // 0x0000000141809EE0

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413F77E0
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_1413B3EE0* pTransport;       // 0x10

    __forceinline ServiceBase_1413F77E0(ITransport_1413B3EE0* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)g_0000000141809EE0;
        pTransport->AddService(ServiceInfo_1413F77E0{ n, String_140035890("charlist", 8), String_140035890("classic.protocol.external.v1.charlist.Charlist", 46), String_140035890("", 0), false });
    }
};

struct Service_1413F77E0 : ServiceBase_1413F77E0
{
    Service_1413F77E0(ITransport_1413B3EE0* p);
};

// 0x00000001413F77E0
Service_1413F77E0::Service_1413F77E0(ITransport_1413B3EE0* p) : ServiceBase_1413F77E0(p, 0x99240FF0)
{
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xEC293183, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("BatchUpdateCharacters", 21));
        sub_00000001413F7A80(&tMessage, pTransport, &(Callback_1413F77E0&)Callback_1413F77E0(g_0000000141804538, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x38014BB6, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("UpdateCharacter", 15));
        sub_00000001413F7D80(&tMessage, pTransport, &(Callback_1413F77E0&)Callback_1413F77E0(g_0000000141809EB0, this));
        pTransport->AddHandler(tMessage);
    }
}
