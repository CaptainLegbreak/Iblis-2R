// Source by chat 2r-c1a7 (claude-cloud-c1), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct ByteRange_14035ECA0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035ECA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, ByteRange_14035ECA0* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_14035ECA0
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;                     // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                          // 0x00
    char unk0x04[0x08 - 0x04];
    int id;                            // 0x08
    char unk0x0C[0x10 - 0x0C];
    PlayerData_14035ECA0* pPlayerData;      // 0x10
    char unk0x18[0xD8 - 0x18];
    void* pUnkD8;                              // 0xD8
};

#pragma pack(push, 1)
struct PartyPacket_14035ECA0
{
    unsigned char nCmd;
    int id;
    unsigned short nPartyId;
};
#pragma pack(pop)

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pPlayer);   // 0x000000014037E960

inline void SendToClient_14035ECA0(D2UnitStrc* pPlayer, const char* pData, int nSize)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return;
    Target_14035EB80* pTarget = pPlayer->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    int nId = pTarget->nId;
    ByteRange_14035ECA0 data = { pData, pData + nSize };
    reinterpret_cast<IEventSink_14035ECA0*>(g_0000000141A04A30)->Send(nId, &data);
}

// Sends packet 0x8D (a unit's id and party id) to a player unit's target.
// 0x000000014035ECA0
void sub_000000014035ECA0(D2UnitStrc* pPlayer, D2UnitStrc* pUnit)
{
    PartyPacket_14035ECA0 packet;
    packet.nCmd = 0x8D;
    if (!pUnit)
    {
        packet.id = -1;
        packet.nPartyId = 0xFFFF;
    }
    else
    {
        packet.id = pUnit->id;
        packet.nPartyId = (pUnit->pUnkD8 && pUnit->dwUnitType == 0) ? PartyId(pUnit->pUnkD8, pUnit) : 0xFFFF;
    }
    SendToClient_14035ECA0(pPlayer, (const char*)&packet, sizeof(packet));
}
