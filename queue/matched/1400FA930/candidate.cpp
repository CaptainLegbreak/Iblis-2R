struct Unit
{
    char _unk0x00[0x8];
    unsigned int id;   // 0x08
};
struct sub_0000000140CEDC90_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140CEDC90_Link* pNext;
};
#pragma pack(push, 1)
struct Packet_1400FA930
{
    unsigned char nHeader;   // 0x00
    unsigned char nUnitType;   // 0x01
    unsigned int dwUnitId;   // 0x02
};
#pragma pack(pop)
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern sub_0000000140CEDC90_Link* g_0000000141ED9CA8;   // 0x0000000141ED9CA8
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_000000014006EE70(unsigned int dwUnitId, unsigned char nUnitType);   // 0x000000014006EE70

// The id of the unit linked (type-7 link) to the given owner, or -1.
inline unsigned int GetLinkedUnitId_1400FA930(Unit* pOwner)
{
    if (!pOwner)
    {
        return 0xFFFFFFFF;
    }
    sub_0000000140CEDC90_Link* pLink = g_0000000141ED9CA8;
    const unsigned int dwOwnerId = pOwner->id;
    while (pLink && !(pLink->nType == 7 && pLink->dwOwnerId == dwOwnerId))
    {
        pLink = pLink->pNext;
    }
    return pLink ? pLink->dwUnitId : 0xFFFFFFFF;
}

// Passes the packet's unit on, unless it is a player-type unit linked to the local player.
// 0x00000001400FA930
void sub_00000001400FA930(Packet_1400FA930* pPacket)
{
    const unsigned int dwUnitId = pPacket->dwUnitId;
    if (pPacket->nUnitType == 1)
    {
        if (dwUnitId == GetLinkedUnitId_1400FA930(sub_0000000140073B10(g_PlayerIndex)))
        {
            return;
        }
    }
    sub_000000014006EE70(dwUnitId, pPacket->nUnitType);
}
