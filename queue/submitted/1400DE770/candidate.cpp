struct Unit
{
    char _unk0x00[0x8];
    unsigned int id;   // 0x08
};
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    char _unk0x24[0xC];
    sub_0000000140C6D100_Link* pNext;
};
#pragma pack(push, 1)
struct Packet_1400DE770
{
    unsigned char nHeader;   // 0x00
    unsigned char nUnitType;   // 0x01
    unsigned int dwUnitId;   // 0x02
};
#pragma pack(pop)
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

// The id of the unit linked (type-7 link) to the given owner, or -1.
inline unsigned int GetLinkedUnitId_1400DE770(Unit* pOwner)
{
    if (!pOwner)
    {
        return 0xFFFFFFFF;
    }
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    const unsigned int dwOwnerId = pOwner->id;
    while (pLink && !(pLink->nType == 7 && pLink->dwOwnerId == dwOwnerId))
    {
        pLink = pLink->pNext;
    }
    return pLink ? pLink->dwUnitId : 0xFFFFFFFF;
}

// Passes the packet's unit on, unless it is a player-type unit linked to the local player.
// 0x00000001400DE770
void sub_00000001400DE770(Packet_1400DE770* pPacket)
{
    const unsigned int dwUnitId = pPacket->dwUnitId;
    if (pPacket->nUnitType == 1)
    {
        if (dwUnitId == GetLinkedUnitId_1400DE770(sub_000000014006B290(g_PlayerIndex)))
        {
            return;
        }
    }
    CLIENT_RemoveUnit(dwUnitId, pPacket->nUnitType);
}
