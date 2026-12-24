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

struct ServiceInfo_14135CD30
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
    virtual void AddService(const ServiceInfo_14135CD30& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_000000014135D1F0(Object_141326A60* pMessage);   // 0x000000014135D1F0
void sub_000000014135D390(Object_141326A60* pMessage);   // 0x000000014135D390
void sub_000000014135D530(Object_141326A60* pMessage);   // 0x000000014135D530
void sub_000000014135D6D0(Object_141326A60* pMessage);   // 0x000000014135D6D0
void sub_000000014135D870(Object_141326A60* pMessage);   // 0x000000014135D870
void sub_000000014135DA10(Object_141326A60* pMessage);   // 0x000000014135DA10
void sub_000000014135DBB0(Object_141326A60* pMessage);   // 0x000000014135DBB0
void sub_000000014135DD50(Object_141326A60* pMessage);   // 0x000000014135DD50

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_14135CD30
{
    unsigned int nId;                       // 0x00
    ITransport_141325B70* pTransport;       // 0x08

    __forceinline ServiceBase_14135CD30(ITransport_141325B70* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_14135CD30{ n, String_1400357E0("character", 9), String_1400357E0("classic.protocol.external.v1.character.Character", 48), String_1400357E0("", 0), false });
    }
};

struct Service_14135CD30 : ServiceBase_14135CD30
{
    Service_14135CD30(ITransport_141325B70* p);
};

// 0x000000014135CD30
Service_14135CD30::Service_14135CD30(ITransport_141325B70* p) : ServiceBase_14135CD30(p, 0x607FD196)
{
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x43AFEB5, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("CreateCharacter", 15));
        sub_000000014135D1F0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xA1D52098, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("DeleteCharacter", 15));
        sub_000000014135D390((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xB0A7DAD2, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ConvertCharacter", 16));
        sub_000000014135D530((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x47821811, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ReadCharacterList", 17));
        sub_000000014135D6D0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x6A706AC6, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("UseCharacter", 12));
        sub_000000014135D870((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x9486951E, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SetCharacterName", 16));
        sub_000000014135DA10((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x7837A6D8, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("ListCharacterTemplates", 22));
        sub_000000014135DBB0((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x8824EB37, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("CreateCharactersFromTemplates", 29));
        sub_000000014135DD50((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
