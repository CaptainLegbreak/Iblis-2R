// Quests.cpp: sends packet 0x5D (quest nQuestId, flags 2) to the player's client.

struct D2UnitStrc;
struct D2ClientStrc;

struct D2GSPacketSrv5D
{
    unsigned char nHeader;                           // +0x00
    unsigned char nQuestId;                          // +0x01
    unsigned char nFlags;                            // +0x02
    unsigned char _unk0x03;
    unsigned short _unk0x04;
};

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047C110(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket);   // 0x000000014047C110

// 0x0000000140513DE0
void sub_0000000140513DE0(D2UnitStrc* pPlayer, unsigned char nQuestId)
{
    D2GSPacketSrv5D packet5D = {};
    packet5D.nHeader = 0x5D;
    packet5D.nFlags = 2;
    packet5D.nQuestId = nQuestId;
    sub_000000014047C110(SUNIT_GetClientFromPlayer(pPlayer), &packet5D);
}
