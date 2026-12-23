#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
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
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x22 - 0x15];
    bool bBossKilled;                           // 0x22
    bool timerStarted;                          // 0x23
};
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
    virtual void Send(int nTarget, StringRange_14035EB80* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
bool sub_000000014040C6C0(D2QuestDataStrc* quest);   // 0x000000014040C6C0
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10

#pragma pack(push, 1)
struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nNewState;                // 0x03
    unsigned short unk0x04;                 // 0x04
};
#pragma pack(pop)

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}
inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, nQuest, nState);
}
inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}
inline void CLIENTS_SendPacket5D(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket)
{
    D2GSPacketSrv5D tPacket = *pPacket;
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket + 1) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
    }
}

// Quest 11: when a player who has it starts it, everyone gets the quest and the player's log is told; the step the
// quest goes on from comes from the player's own flags.
// 0x000000014040C920
void sub_000000014040C920(D2QuestDataStrc* pData, D2QuestArgStrc* pQuestArg)
{
    D2QuestDataStrc* const pQuestData = pData;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 11, 1))
    {
        QUESTS_SetGlobalState(pQuestData->pGame, 11, 13);
        return;
    }
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 11, 2))
        return;
    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    if (!sub_000000014040C6C0(pQuestData))
    {
        pQuestData->timerStarted = true;
        D2GSPacketSrv5D tPacket = {};
        tPacket.nHeader = 0x5D;
        tPacket.nQuestId = 10;
        tPacket.nFlags = 1;
        CLIENTS_SendPacket5D(SUNIT_GetClientFromPlayer(pPlayer), &tPacket);
    }
    else
        pQuestData->bBossKilled = true;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 4))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 3))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 2;
    }
    else
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 1;
    }
}
