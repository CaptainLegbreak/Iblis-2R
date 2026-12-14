struct StringRange_1403C69A0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_1403C69A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_1403C69A0* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_1403C69A0
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;                     // 0xF0
};

struct Unit_1403C69A0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_1403C69A0* pPlayerData;             // 0x10
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct Packet_1403C69A0
{
    unsigned char nCommand;                 // 0x00
    short nValue;                           // 0x01
};
#pragma pack(pop)

// Sends packet 0x3F with the value to a player unit's client; always reports success.
// 0x00000001403C69A0
int sub_00000001403C69A0(void* pUnused, Unit_1403C69A0* pUnit, short nValue)
{
    if (pUnit && pUnit->nUnitType == 0)
    {
        Packet_1403C69A0 tPacket;
        tPacket.nCommand = 0x3F;
        tPacket.nValue = nValue;
        Target_14035EB80* pTarget = pUnit->pPlayerData->pTarget;
        if (pTarget)
        {
            sub_000000014035FA10(pTarget);
            StringRange_1403C69A0 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
            reinterpret_cast<IEventSink_1403C69A0*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
        }
    }
    return 1;
}
