struct StringRange_14036BAF0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14036BAF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14036BAF0* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14036BAF0
{
    int nId;
};

struct PlayerData_14036BAF0
{
    char unk0x00[0xF0];
    Target_14036BAF0* pTarget;                     // 0xF0
};

struct Unit_14036BAF0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_14036BAF0* pPlayerData;             // 0x10
};

void sub_000000014035FA10(Target_14036BAF0* pTarget);   // 0x000000014035FA10

struct Header_14036BAF0
{
    unsigned char nCommand;     // 0x00
    unsigned char nValue;       // 0x01
    unsigned char nKind;        // 0x02
    unsigned char nPad;         // 0x03
};

#pragma pack(push, 1)
struct Packet_14036BAF0
{
    Header_14036BAF0 tHeader;   // 0x00
    unsigned short nExtra;      // 0x04
};
#pragma pack(pop)

inline Header_14036BAF0 MakeHeader_14036BAF0(unsigned char nValue)
{
    Header_14036BAF0 tHeader = {};
    tHeader.nCommand = 0x5D;
    tHeader.nKind = 2;
    tHeader.nValue = nValue;
    return tHeader;
}

inline Packet_14036BAF0 MakePacket_14036BAF0(Header_14036BAF0 tHeader)
{
    Packet_14036BAF0 tPacket;
    tPacket.nExtra = 0;
    tPacket.tHeader = tHeader;
    return tPacket;
}

// Sends the six-byte command 0x5D (kind 2) with nValue for a player unit's target to the event sink.
// 0x000000014036BAF0
void sub_000000014036BAF0(Unit_14036BAF0* pUnit, unsigned char nValue)
{
    Header_14036BAF0 tHeader = MakeHeader_14036BAF0(nValue);
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    Packet_14036BAF0 tPacket = MakePacket_14036BAF0(tHeader);
    Target_14036BAF0* pTarget = pUnit->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    int nId = pTarget->nId;
    StringRange_14036BAF0 name = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14036BAF0*>(g_0000000141A04A30)->Send(nId, &name);
}
