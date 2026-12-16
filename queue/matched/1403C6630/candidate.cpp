#include "D2Assert.h"

struct D2Act1Quest4Strc
{
    unsigned short nStoneOrder[5];          // 0x00
    char unk0x0A[0x4A - 0x0A];
    unsigned char bMonolithStonesOrdered;   // 0x4A
};

struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x20 - 0x04];
    D2Act1Quest4Strc tQuestDataEx;          // 0x20
    char unk0x6C[0x310 - 0x6C];
    D2QuestDataStrc* next;                  // 0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2ClientStrc
{
    int nClientId;                          // 0x00
};

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

#pragma pack(push, 1)
struct D2GSPacketSrv50
{
    unsigned char nHeader;                  // 0x00
    unsigned short nQuestId;                // 0x01
    unsigned short nParams[6];              // 0x03
};
#pragma pack(pop)

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
// iblis: differs the target the other units name is the player's client, whose first field is its id
void ACT1Q4_SetMonolithOrder(D2QuestDataStrc* pQuestData);   // 0x0000000140425650

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void D2GAME_SendPacket0x50(D2ClientStrc* pClient, const D2GSPacketSrv50& tSource)
{
    D2GSPacketSrv50 tPacket = tSource;
    if (!pClient)
        return;
    sub_000000014035FA10(pClient);
    StringRange_14035EB80 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

// Adapted from Iblis-Codex ACT1Q4_SendStoneOrderToClient (1.14d 0x00593CB0, Source/D2Game/Quests/a1q4.cpp).
// 0x00000001403C6630
bool ACT1Q4_SendStoneOrderToClient(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (!pQuestData)
        return true;
    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestDataEx->bMonolithStonesOrdered)
    {
        pQuestDataEx->bMonolithStonesOrdered = 1;
        ACT1Q4_SetMonolithOrder(pQuestData);
    }
    D2GSPacketSrv50 packet = {};
    packet.nHeader = 0x50;
    packet.nQuestId = 4;
    D2ClientStrc* pClient = UNITS_GetClient(pUnit);
    for (int i = 0; i < 5; ++i)
    {
        packet.nParams[i] = pQuestDataEx->nStoneOrder[i] - 17;
        D2_ASSERT(packet.nParams[i] < 5);
    }
    D2GAME_SendPacket0x50(pClient, packet);
    return true;
}
