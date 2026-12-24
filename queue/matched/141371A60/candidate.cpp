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

struct ServiceInfo_141371A60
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

struct Callable_141371A60
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141717638[];   // 0x0000000141717638
extern void* g_000000014171CFF0[];   // 0x000000014171CFF0
extern void* g_000000014171DA80[];   // 0x000000014171DA80
extern void* g_000000014171DAB0[];   // 0x000000014171DAB0
extern void* g_000000014171E6D8[];   // 0x000000014171E6D8
extern void* g_000000014171E648[];   // 0x000000014171E648

// The callback a message goes to: a function object in place that carries the service.
struct Callback_141371A60
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_141371A60(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_141371A60()
    {
        Callable_141371A60* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_141371A60*)(nValue & ~1ull) : (Callable_141371A60*)this;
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
    virtual void AddService(const ServiceInfo_141371A60& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_00000001413730E0(Object_141326A60* pMessage);   // 0x00000001413730E0
void sub_0000000141373280(Object_141326A60* pMessage);   // 0x0000000141373280
void sub_0000000141373420(Object_141326A60* pMessage);   // 0x0000000141373420
void sub_00000001413735C0(Object_141326A60* pMessage);   // 0x00000001413735C0
void sub_0000000141373760(Object_141326A60* pMessage);   // 0x0000000141373760
void sub_0000000141373900(Object_141326A60* pMessage);   // 0x0000000141373900
void sub_0000000141373AA0(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141371A60* pCallback);   // 0x0000000141373AA0
void sub_0000000141373DA0(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141371A60* pCallback);   // 0x0000000141373DA0
void sub_00000001413740A0(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141371A60* pCallback);   // 0x00000001413740A0
void sub_00000001413743A0(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141371A60* pCallback);   // 0x00000001413743A0
void sub_00000001413746A0(Object_141326A60* pMessage);   // 0x00000001413746A0
void sub_0000000141374840(Object_141326A60* pMessage);   // 0x0000000141374840
void sub_00000001413749E0(Object_141326A60* pMessage);   // 0x00000001413749E0
void sub_0000000141374B80(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141371A60* pCallback);   // 0x0000000141374B80
extern char g_000000014171E5E0[];   // 0x000000014171E5E0

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_141371A60
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_141325B70* pTransport;       // 0x10

    __forceinline ServiceBase_141371A60(ITransport_141325B70* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)g_000000014171E5E0;
        pTransport->AddService(ServiceInfo_141371A60{ n, String_1400357E0("lobby", 5), String_1400357E0("classic.protocol.v1.lobby.Lobby", 31), String_1400357E0("", 0), false });
    }
};

struct Service_141371A60 : ServiceBase_141371A60
{
    Service_141371A60(ITransport_141325B70* p);
};

// 0x0000000141371A60
Service_141371A60::Service_141371A60(ITransport_141325B70* p) : ServiceBase_141371A60(p, 0x7AF1AFBF)
{
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x346DA52D, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("CreateLobby", 11));
        sub_00000001413730E0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x6FFBF1D4, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("AcceptLobbyInvite", 17));
        sub_0000000141373280((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x1CB63A81, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("RejectLobbyInvite", 17));
        sub_0000000141373420((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xB45831A2, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("DisbandLobby", 12));
        sub_0000000141373280((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xE5B584B2, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("LeaveLobby", 10));
        sub_0000000141373280((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x7203F2BB, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("KickFromLobby", 13));
        sub_00000001413735C0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x72C4D55F, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("PromoteToLeader", 15));
        sub_0000000141373760((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x2E8B08B7, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("InviteToLobby", 13));
        sub_0000000141373900((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xB94690DE, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("NewInvite", 9));
        sub_0000000141373AA0(&tMessage, pTransport, &(Callback_141371A60&)Callback_141371A60(g_0000000141717638, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x31762F8, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("LobbyUpdate", 11));
        sub_0000000141373DA0(&tMessage, pTransport, &(Callback_141371A60&)Callback_141371A60(g_000000014171CFF0, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x988DEF8B, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("LobbyDisbanded", 14));
        sub_00000001413740A0(&tMessage, pTransport, &(Callback_141371A60&)Callback_141371A60(g_000000014171DA80, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x5F1C4880, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("LobbyKicked", 11));
        sub_00000001413740A0(&tMessage, pTransport, &(Callback_141371A60&)Callback_141371A60(g_000000014171DAB0, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x4D46943F, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("PromotedToLeader", 16));
        sub_00000001413743A0(&tMessage, pTransport, &(Callback_141371A60&)Callback_141371A60(g_000000014171E6D8, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xC4EBDAB0, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SetLobbyMeta", 12));
        sub_00000001413746A0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x1E0592E, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SetSelfMeta", 11));
        sub_0000000141374840((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x9733C0C, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SendChatMessage", 15));
        sub_00000001413749E0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x9AC3F052, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ChatMessageRecv", 15));
        sub_0000000141374B80(&tMessage, pTransport, &(Callback_141371A60&)Callback_141371A60(g_000000014171E648, this));
        pTransport->AddHandler(tMessage);
    }
}
