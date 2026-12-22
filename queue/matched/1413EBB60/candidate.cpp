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

struct ServiceInfo_1413EBB60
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
    virtual void AddService(const ServiceInfo_1413EBB60& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_00000001413EC020(Object_1413B4DE0* pMessage);   // 0x00000001413EC020
void sub_00000001413EC1C0(Object_1413B4DE0* pMessage);   // 0x00000001413EC1C0
void sub_00000001413EC360(Object_1413B4DE0* pMessage);   // 0x00000001413EC360
void sub_00000001413EC500(Object_1413B4DE0* pMessage);   // 0x00000001413EC500
void sub_00000001413EC6A0(Object_1413B4DE0* pMessage);   // 0x00000001413EC6A0
void sub_00000001413EC840(Object_1413B4DE0* pMessage);   // 0x00000001413EC840
void sub_00000001413EC9E0(Object_1413B4DE0* pMessage);   // 0x00000001413EC9E0
void sub_00000001413ECB80(Object_1413B4DE0* pMessage);   // 0x00000001413ECB80

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413EBB60
{
    unsigned int nId;                       // 0x00
    ITransport_1413B3EE0* pTransport;       // 0x08

    __forceinline ServiceBase_1413EBB60(ITransport_1413B3EE0* p, unsigned int n) : nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_1413EBB60{ n, String_140035890("character", 9), String_140035890("classic.protocol.external.v1.character.Character", 48), String_140035890("", 0), false });
    }
};

struct Service_1413EBB60 : ServiceBase_1413EBB60
{
    Service_1413EBB60(ITransport_1413B3EE0* p);
};

// 0x00000001413EBB60
Service_1413EBB60::Service_1413EBB60(ITransport_1413B3EE0* p) : ServiceBase_1413EBB60(p, 0x607FD196)
{
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x43AFEB5, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("CreateCharacter", 15));
        sub_00000001413EC020((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xA1D52098, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("DeleteCharacter", 15));
        sub_00000001413EC1C0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0xB0A7DAD2, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("ConvertCharacter", 16));
        sub_00000001413EC360((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x47821811, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("ReadCharacterList", 17));
        sub_00000001413EC500((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x6A706AC6, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("UseCharacter", 12));
        sub_00000001413EC6A0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x9486951E, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("SetCharacterName", 16));
        sub_00000001413EC840((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x7837A6D8, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("ListCharacterTemplates", 22));
        sub_00000001413EC9E0((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_1413B3150 tMessage(nService, 0x8824EB37, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("CreateCharactersFromTemplates", 29));
        sub_00000001413ECB80((Object_1413B4DE0*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
}
