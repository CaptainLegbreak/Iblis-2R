struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_1404395B0
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;              // 0xF0
};

struct Unit_1404395B0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_1404395B0* pPlayerData;      // 0x10
};

struct Context_1404395B0
{
    char unk0x00[0x18];
    Unit_1404395B0* pUnit;                  // 0x18
};

struct Source_1404395B0
{
    char unk0x00[0x1C];
    unsigned char nValue;                   // 0x1C
};

union Header_1404395B0
{
    struct
    {
        unsigned char nId;                  // 0x00
        unsigned char nGroup;               // 0x01
        unsigned char nValue;               // 0x02
        unsigned char nArg;                 // 0x03
    };
    unsigned int nRaw;
};

struct Packet_1404395B0
{
    Header_1404395B0 header;                // 0x00
    unsigned short nExtra;                  // 0x04
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

// Sends a six-byte packet 0x5D/0x10 for the context's player unit's target to the event sink.
// 0x00000001404395B0
void sub_00000001404395B0(Source_1404395B0* pSource, Context_1404395B0* pContext, unsigned char nArg)
{
    Header_1404395B0 header;
    header.nId = 0x5D;
    header.nGroup = 0x10;
    header.nValue = pSource->nValue;
    header.nArg = nArg;
    Unit_1404395B0* pUnit = pContext->pUnit;
    if (pUnit && pUnit->nUnitType == 0)
    {
        Packet_1404395B0 packet;
        packet.nExtra = 0;
        Target_14035EB80* pTarget = pUnit->pPlayerData->pTarget;
        packet.header.nRaw = header.nRaw;
        if (pTarget)
        {
            sub_000000014035FA10(pTarget);
            int nId = pTarget->nId;
            StringRange_14035EB80 data = { reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet) };
            reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(nId, &data);
        }
    }
}
