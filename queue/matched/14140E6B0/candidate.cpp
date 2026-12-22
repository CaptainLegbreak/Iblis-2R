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

struct ServiceInfo_14140E6B0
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
    virtual void AddService(const ServiceInfo_14140E6B0& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_000000014140EAE0(Object_1413B4DE0* pMessage);   // 0x000000014140EAE0
void sub_000000014140EC80(Object_1413B4DE0* pMessage);   // 0x000000014140EC80

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_14140E6B0
{
    unsigned int nId;                       // 0x00
    ITransport_1413B3EE0* pTransport;       // 0x08

    __forceinline ServiceBase_14140E6B0(ITransport_1413B3EE0* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_14140E6B0{ n, String_140035890("network", 7), String_140035890("classic.protocol.v1.network.Network", 35), String_140035890("", 0), false });
    }
};

struct Service_14140E6B0 : ServiceBase_14140E6B0
{
    Service_14140E6B0(ITransport_1413B3EE0* p);
};

// 0x000000014140E6B0
Service_14140E6B0::Service_14140E6B0(ITransport_1413B3EE0* p) : ServiceBase_14140E6B0(p, 0x44432E9B)
{
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x7D47C51F, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GetEchoServerList", 17));
        sub_000000014140EAE0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xE0C9A88C, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SendUDPTest", 11));
        sub_000000014140EC80((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
