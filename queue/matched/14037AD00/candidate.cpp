struct StringRange_14037AD00
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14037AD00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14037AD00* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

struct PlayerData_14037AD00
{
    char unk0x00[0xF0];
    Target_140313930* pTarget;                     // 0xF0
};

struct Unit_14037AD00
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_14037AD00* pPlayerData;             // 0x10
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Packet_14037AD00
{
    unsigned char nCommand;                 // 0x00
    short nValue;                           // 0x01
};
#pragma pack(pop)

// Sends packet 0x3F with the value to a player unit's client; always reports success.
// 0x000000014037AD00
int sub_000000014037AD00(void* pUnused, Unit_14037AD00* pUnit, short nValue)
{
    if (pUnit && pUnit->nUnitType == 0)
    {
        Packet_14037AD00 tPacket;
        tPacket.nCommand = 0x3F;
        tPacket.nValue = nValue;
        Target_140313930* pTarget = pUnit->pPlayerData->pTarget;
        if (pTarget)
        {
            sub_00000001403147B0(pTarget);
            StringRange_14037AD00 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
            reinterpret_cast<IEventSink_14037AD00*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
        }
    }
    return 1;
}
