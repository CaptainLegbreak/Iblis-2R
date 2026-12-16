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

struct Target_14035ECA0
{
    int nId;
};

struct PlayerData_14035ECA0
{
    char unk0x00[0xF0];
    Target_14035ECA0* pTarget;                     // 0xF0
};

struct Unit_14035ECA0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x08 - 0x04];
    int nUnitId;                            // 0x08
    char unk0x0C[0x10 - 0x0C];
    PlayerData_14035ECA0* pPlayerData;      // 0x10
    char unk0x18[0xD8 - 0x18];
    void* pD8;                              // 0xD8
};

#pragma pack(push, 1)
struct PartyPacket_14035ECA0
{
    unsigned char nCmd;
    int nUnitId;
    unsigned short nPartyId;
};
#pragma pack(pop)

void sub_000000014035FA10(Target_14035ECA0* pTarget);   // 0x000000014035FA10
unsigned short sub_000000014037E960(void* pD8, Unit_14035ECA0* pPlayer);   // 0x000000014037E960

inline void SendToClient_14035ECA0(Unit_14035ECA0* pPlayer, const char* pData, int nSize)
{
    if (!pPlayer || pPlayer->nUnitType != 0)
        return;
    Target_14035ECA0* pTarget = pPlayer->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    int nId = pTarget->nId;
    ByteRange_14035ECA0 data = { pData, pData + nSize };
    reinterpret_cast<IEventSink_14035ECA0*>(g_0000000141A04A30)->Send(nId, &data);
}

// Sends packet 0x8D (a unit's id and party id) to a player unit's target.
// 0x000000014035ECA0
void sub_000000014035ECA0(Unit_14035ECA0* pPlayer, Unit_14035ECA0* pUnit)
{
    PartyPacket_14035ECA0 packet;
    packet.nCmd = 0x8D;
    if (!pUnit)
    {
        packet.nUnitId = -1;
        packet.nPartyId = 0xFFFF;
    }
    else
    {
        packet.nUnitId = pUnit->nUnitId;
        packet.nPartyId = (pUnit->pD8 && pUnit->nUnitType == 0) ? sub_000000014037E960(pUnit->pD8, pUnit) : 0xFFFF;
    }
    SendToClient_14035ECA0(pPlayer, (const char*)&packet, sizeof(packet));
}
