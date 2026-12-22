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

struct ServiceInfo_141400870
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

struct Callable_141400870
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141804538[];   // 0x0000000141804538
extern void* g_0000000141809EB0[];   // 0x0000000141809EB0
extern void* g_000000014180A870[];   // 0x000000014180A870
extern void* g_000000014180A810[];   // 0x000000014180A810
extern void* g_000000014180B500[];   // 0x000000014180B500
extern void* g_000000014180B590[];   // 0x000000014180B590

// The callback a message goes to: a function object in place that carries the service.
struct Callback_141400870
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_141400870(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_141400870()
    {
        Callable_141400870* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_141400870*)(nValue & ~1ull) : (Callable_141400870*)this;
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
    virtual void AddService(const ServiceInfo_141400870& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_0000000141401EF0(Object_1413B4DE0* pMessage);   // 0x0000000141401EF0
void sub_0000000141402090(Object_1413B4DE0* pMessage);   // 0x0000000141402090
void sub_0000000141402230(Object_1413B4DE0* pMessage);   // 0x0000000141402230
void sub_00000001414023D0(Object_1413B4DE0* pMessage);   // 0x00000001414023D0
void sub_0000000141402570(Object_1413B4DE0* pMessage);   // 0x0000000141402570
void sub_0000000141402710(Object_1413B4DE0* pMessage);   // 0x0000000141402710
void sub_00000001414028B0(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_141400870* pCallback);   // 0x00000001414028B0
void sub_0000000141402BB0(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_141400870* pCallback);   // 0x0000000141402BB0
void sub_0000000141402EB0(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_141400870* pCallback);   // 0x0000000141402EB0
void sub_00000001414031B0(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_141400870* pCallback);   // 0x00000001414031B0
void sub_00000001414034B0(Object_1413B4DE0* pMessage);   // 0x00000001414034B0
void sub_0000000141403650(Object_1413B4DE0* pMessage);   // 0x0000000141403650
void sub_00000001414037F0(Object_1413B4DE0* pMessage);   // 0x00000001414037F0
void sub_0000000141403990(Owner_1413B3150* pMessage, ITransport_1413B3EE0* pTransport, Callback_141400870* pCallback);   // 0x0000000141403990
extern char g_000000014180B5F0[];   // 0x000000014180B5F0

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_141400870
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_1413B3EE0* pTransport;       // 0x10

    __forceinline ServiceBase_141400870(ITransport_1413B3EE0* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)g_000000014180B5F0;
        pTransport->AddService(ServiceInfo_141400870{ n, String_140035890("lobby", 5), String_140035890("classic.protocol.v1.lobby.Lobby", 31), String_140035890("", 0), false });
    }
};

struct Service_141400870 : ServiceBase_141400870
{
    Service_141400870(ITransport_1413B3EE0* p);
};

// 0x0000000141400870
Service_141400870::Service_141400870(ITransport_1413B3EE0* p) : ServiceBase_141400870(p, 0x7AF1AFBF)
{
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x346DA52D, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("CreateLobby", 11));
        sub_0000000141401EF0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x6FFBF1D4, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("AcceptLobbyInvite", 17));
        sub_0000000141402090((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x1CB63A81, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("RejectLobbyInvite", 17));
        sub_0000000141402230((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xB45831A2, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("DisbandLobby", 12));
        sub_0000000141402090((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xE5B584B2, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("LeaveLobby", 10));
        sub_0000000141402090((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x7203F2BB, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("KickFromLobby", 13));
        sub_00000001414023D0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x72C4D55F, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("PromoteToLeader", 15));
        sub_0000000141402570((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x2E8B08B7, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("InviteToLobby", 13));
        sub_0000000141402710((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xB94690DE, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("NewInvite", 9));
        sub_00000001414028B0(&tMessage, pTransport, &(Callback_141400870&)Callback_141400870(g_0000000141804538, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x31762F8, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("LobbyUpdate", 11));
        sub_0000000141402BB0(&tMessage, pTransport, &(Callback_141400870&)Callback_141400870(g_0000000141809EB0, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x988DEF8B, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("LobbyDisbanded", 14));
        sub_0000000141402EB0(&tMessage, pTransport, &(Callback_141400870&)Callback_141400870(g_000000014180A870, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x5F1C4880, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("LobbyKicked", 11));
        sub_0000000141402EB0(&tMessage, pTransport, &(Callback_141400870&)Callback_141400870(g_000000014180A810, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x4D46943F, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("PromotedToLeader", 16));
        sub_00000001414031B0(&tMessage, pTransport, &(Callback_141400870&)Callback_141400870(g_000000014180B500, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xC4EBDAB0, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SetLobbyMeta", 12));
        sub_00000001414034B0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x1E0592E, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SetSelfMeta", 11));
        sub_0000000141403650((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x9733C0C, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SendChatMessage", 15));
        sub_00000001414037F0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x9AC3F052, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("ChatMessageRecv", 15));
        sub_0000000141403990(&tMessage, pTransport, &(Callback_141400870&)Callback_141400870(g_000000014180B590, this));
        pTransport->AddHandler(tMessage);
    }
}
