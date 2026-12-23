typedef unsigned char uint8_t;

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, StringRange_14035EB80* pPacket);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;                                // 0x00
};

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    Target_14035EB80* pClient;              // 0xF0
};

struct StatList;
struct StatRecord;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwMode;                             // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* stats;                  // 0x088
    char unk0x090[0xD8 - 0x90];
    void* pUnkD8;                            // 0x0D8
    char unk0x0E0[0x1BD - 0xE0];
    uint8_t nVersion;                       // 0x1BD
};

struct Node_14037F410
{
    unsigned int nUnitId;                   // 0x00
    unsigned short n4;                  // 0x04
    char unk0x06[0x10 - 0x06];
    unsigned short nField10;                // 0x10
};

Node_14037F410* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50
StatRecord* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
unsigned short sub_000000014037E960(void* pUnkD8, D2UnitStrc* pPlayer);   // 0x000000014037E960
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct Packet_14035E6A0
{
    uint8_t nHeader;                        // 0x00
    unsigned int nUnitId;                   // 0x01
    unsigned short nPartyId;                // 0x05
    unsigned short nLevel;                  // 0x07
    unsigned short nRelation;               // 0x09
    unsigned short nInParty;                // 0x0B
};
#pragma pack(pop)

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline Target_14035EB80* PLAYER_GetClient(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline unsigned short PARTY_GetPartyIdForUnit(D2UnitStrc* pUnit)
{
    if (!pUnit || !pUnit->pUnkD8 || pUnit->dwUnitType != 0)
        return 0xFFFF;
    return sub_000000014037E960(pUnit->pUnkD8, pUnit);
}

inline unsigned short PLRLIST_GetFlags(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    Node_14037F410* pNode = sub_000000014037EA50(pPlayer, pOther);
    if (pPlayer == pOther)
        return 0;
    if (pNode)
        return pNode->n4;
    return 0;
}

inline unsigned short PLRLIST_GetField10(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    Node_14037F410* pNode = sub_000000014037EA50(pPlayer, pOther);
    if (pPlayer == pOther)
        return 1;
    if (pNode)
        return pNode->nField10;
    return 0;
}

// Tells a player's client about another player: party, level and how the two stand to each other.
// 0x000000014035E6A0
void sub_000000014035E6A0(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    Target_14035EB80* pClient = PLAYER_GetClient(pPlayer);
    Packet_14035E6A0 tPacket;
    tPacket.nHeader = 0x75;
    tPacket.nUnitId = UNITS_GetUnitId(pOther);
    tPacket.nLevel = STATLIST_UnitGetStatValue(pOther, 12, 0);
    tPacket.nPartyId = PARTY_GetPartyIdForUnit(pOther);
    tPacket.nRelation = PLRLIST_GetFlags(pPlayer, pOther);
    tPacket.nInParty = PLRLIST_GetField10(pPlayer, pOther);
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = {(const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket)};
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
    }
}
