// 0x00000001405D9710  Source/D2Game/Quests/a1q4.cpp
// Based on Iblis-Codex ACT1Q4_SendStoneOrderToClient (Source/D2Game/QUESTS/a1q4.cpp): orders the cairn stones once and
// sends the player the order (packet 0x50, quest 4, the five stones as 0 to 4). D2R keeps the quest's extra data
// inside the quest object at +0x20 and asserts each stone index instead of halting, sending 0 for a bad one.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

#pragma pack(push, 1)
struct D2GSPacketSrv50
{
    unsigned char nHeader;                           // +0x00
    unsigned short nQuestId;                         // +0x01
    unsigned short nParams[6];                       // +0x03
};
#pragma pack(pop)

struct D2Act1Quest4Strc
{
    unsigned short nStoneOrder[5];                   // +0x00
    char _unk0x0A[0x40];
    unsigned char bMonolithStonesOrdered;            // +0x4A
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void ACT1Q4_SetMonolithOrder(D2QuestDataStrc* pQuestData);   // 0x00000001405DB920
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047E5D0(D2ClientStrc* pClient, D2GSPacketSrv50* pPacket);   // 0x000000014047E5D0

// 0x00000001405D9710
void ACT1Q4_SendStoneOrderToClient(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (!pQuestData)
    {
        return;
    }

    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestDataEx->bMonolithStonesOrdered)
    {
        pQuestDataEx->bMonolithStonesOrdered = 1;
        ACT1Q4_SetMonolithOrder(pQuestData);
    }

    D2GSPacketSrv50 packet = {};
    packet.nHeader = 0x50;
    packet.nQuestId = 4;
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    for (int i = 0; i < 5; ++i)
    {
        packet.nParams[i] = pQuestDataEx->nStoneOrder[i] - 17;
        if (packet.nParams[i] >= 5)
        {
#line 1709 "D2Game\\src\\Quests\\a1q4.cpp"
            D2_ASSERT(packet.nParams[i] < 5);
            packet.nParams[i] = 0;
        }
    }

    sub_000000014047E5D0(pClient, &packet);
}
