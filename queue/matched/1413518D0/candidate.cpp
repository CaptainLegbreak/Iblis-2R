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

struct ServiceInfo_1413518D0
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
    virtual void AddService(const ServiceInfo_1413518D0& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_0000000141351D20(Object_141326A60* pMessage);   // 0x0000000141351D20
void sub_0000000141351EC0(Object_141326A60* pMessage);   // 0x0000000141351EC0
void sub_0000000141352060(Object_141326A60* pMessage);   // 0x0000000141352060
void sub_0000000141352200(Object_141326A60* pMessage);   // 0x0000000141352200
void sub_00000001413523A0(Object_141326A60* pMessage);   // 0x00000001413523A0
void sub_0000000141352540(Object_141326A60* pMessage);   // 0x0000000141352540
void sub_00000001413526E0(Object_141326A60* pMessage);   // 0x00000001413526E0

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413518D0
{
    unsigned int nId;                       // 0x00
    ITransport_141325B70* pTransport;       // 0x08

    __forceinline ServiceBase_1413518D0(ITransport_141325B70* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_1413518D0{ n, String_1400357E0("gamemanagement", 14), String_1400357E0("classic.protocol.external.v1.game_management.GameManagement", 59), String_1400357E0("", 0), false });
    }
};

struct Service_1413518D0 : ServiceBase_1413518D0
{
    Service_1413518D0(ITransport_141325B70* p);
};

// 0x00000001413518D0
Service_1413518D0::Service_1413518D0(ITransport_141325B70* p) : ServiceBase_1413518D0(p, 0x110F2741)
{
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x930FBB99, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameCreate", 10));
        sub_0000000141351D20((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xA5CC1951, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameJoin", 8));
        sub_0000000141351EC0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xA5EA9F6D, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameList", 8));
        sub_0000000141352060((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xB5CD1354, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameDetail", 10));
        sub_0000000141352200((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x5F2DDB05, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameCreateQueueTime", 19));
        sub_00000001413523A0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xA605D1E4, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameMatchmake", 13));
        sub_0000000141352540((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xBB6DCAA4, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameGetSitePingList", 19));
        sub_00000001413526E0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
