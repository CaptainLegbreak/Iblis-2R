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

struct ServiceInfo_1413E0250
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
    virtual void AddService(const ServiceInfo_1413E0250& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_00000001413E06A0(Object_1413B4DE0* pMessage);   // 0x00000001413E06A0
void sub_00000001413E0840(Object_1413B4DE0* pMessage);   // 0x00000001413E0840
void sub_00000001413E09E0(Object_1413B4DE0* pMessage);   // 0x00000001413E09E0
void sub_00000001413E0B80(Object_1413B4DE0* pMessage);   // 0x00000001413E0B80
void sub_00000001413E0D20(Object_1413B4DE0* pMessage);   // 0x00000001413E0D20
void sub_00000001413E0EC0(Object_1413B4DE0* pMessage);   // 0x00000001413E0EC0
void sub_00000001413E1060(Object_1413B4DE0* pMessage);   // 0x00000001413E1060

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413E0250
{
    unsigned int nId;                       // 0x00
    ITransport_1413B3EE0* pTransport;       // 0x08

    __forceinline ServiceBase_1413E0250(ITransport_1413B3EE0* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_1413E0250{ n, String_140035890("gamemanagement", 14), String_140035890("classic.protocol.external.v1.game_management.GameManagement", 59), String_140035890("", 0), false });
    }
};

struct Service_1413E0250 : ServiceBase_1413E0250
{
    Service_1413E0250(ITransport_1413B3EE0* p);
};

// 0x00000001413E0250
Service_1413E0250::Service_1413E0250(ITransport_1413B3EE0* p) : ServiceBase_1413E0250(p, 0x110F2741)
{
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x930FBB99, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameCreate", 10));
        sub_00000001413E06A0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xA5CC1951, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameJoin", 8));
        sub_00000001413E0840((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xA5EA9F6D, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameList", 8));
        sub_00000001413E09E0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xB5CD1354, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameDetail", 10));
        sub_00000001413E0B80((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x5F2DDB05, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameCreateQueueTime", 19));
        sub_00000001413E0D20((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xA605D1E4, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameMatchmake", 13));
        sub_00000001413E0EC0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xBB6DCAA4, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("GameGetSitePingList", 19));
        sub_00000001413E1060((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
