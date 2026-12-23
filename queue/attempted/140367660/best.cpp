#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;

struct D2ClientStrc
{
    int nClientId;                          // 0x00
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    char _unk0x08[0x10 - 0x08];
    void* pQuestFlags;                      // 0x10
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x21D8 - 0x107];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

typedef bool (*QUESTSTATUSFILTER)(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, void* pGlobalFlags, void* pFlags, unsigned char* pStatus);

struct D2QuestDataStrc
{
    int nQuestNo;                           // 0x00
    char _unk0x04[0x10 - 0x04];
    char nActNo;                            // 0x10
    char _unk0x11[0x1C - 0x11];
    unsigned char dwFlags;                  // 0x1C
    char _unk0x1D[0xA6 - 0x1D];
    union
    {
        unsigned char bWussiesSpawned[3];   // 0xA6
        struct
        {
            unsigned short _unk0xA6;        // 0xA6
            unsigned short nMonstersLeft;   // 0xA8
        };
    };
    char _unk0xAA[0xC4 - 0xAA];
    int nSpawnedWussies;                    // 0xC4
    int nFreedWussies;                      // 0xC8
    int nKilledWussies;                     // 0xCC
    char _unk0xD0[0x2F0 - 0xD0];
    int eFilter;                            // 0x2F0
    char _unk0x2F4[0x2F8 - 0x2F4];
    QUESTSTATUSFILTER pfStatusFilter;       // 0x2F8
    char _unk0x300[0x310 - 0x300];
    D2QuestDataStrc* pPrev;                 // 0x310
};

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int eLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* ptDrlgLevel;           // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};

struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nState;                   // 0x03
    unsigned short nParam;                  // 0x04
};

struct StringRange_14035C680
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035C680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035C680* pData);
};

extern char g_0000000141A04A30[];   // 0x0000000141A04A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nVersion, int nLevelId);   // 0x00000001402593D0
void* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014030DF30
void sub_0000000140366AA0(D2QuestDataStrc* pQuest, unsigned char* pStatus, void* pFlags);   // 0x0000000140366AA0
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int ACT5Q2_GetBarbsToBeRescued(D2QuestDataStrc* pQuestData)
{
    int nBarbs = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (!pQuestData->bWussiesSpawned[i])
        {
            nBarbs += 5;
        }
    }

    nBarbs += pQuestData->nSpawnedWussies - pQuestData->nFreedWussies - pQuestData->nKilledWussies;
    if (nBarbs < 0)
    {
        nBarbs = 0;
    }

    return nBarbs;
}

inline int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom)
{
    return pDrlgRoom->ptDrlgLevel->eLevelId;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }

    return DRLGROOM_GetLevelId(pRoom->pDrlgRoom);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    if (!pQuestControl)
    {
        return nullptr;
    }
    for (D2QuestDataStrc* pQuest = pQuestControl->pLastQuest; pQuest; pQuest = pQuest->pPrev)
    {
        if (pQuest->nQuestNo == nQuest)
        {
            return pQuest;
        }
    }
    return nullptr;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }

    return pPlayer->pPlayerData->pClient;
}

inline void SCMD_SendPacket0x5D(D2ClientStrc* pClient, D2GSPacketSrv5D tPacket)
{
    if (!pClient)
    {
        return;
    }
    sub_000000014035FA10(pClient);
    StringRange_14035C680 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035C680*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

// Tells a player in the quest's act how a quest stands: its state and what is left to do.
// After Iblis-Codex's QUESTS_StatusCyclerEx.
// 0x0000000140367660
void QUESTS_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char nQuestId)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, nQuestId);
    if (!pQuestData)
    {
        return;
    }

    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
    {
        return;
    }

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (nLevelId && pQuestData->nActNo == static_cast<char>(DATATBLS_GetActFromLevel(pGame->nDataSet, nLevelId)))
    {
        D2GSPacketSrv5D tSend;
        {
            D2GSPacketSrv5D tPacket;
            tPacket.nHeader = 0x5D;
            tPacket.nQuestId = nQuestId;
            tPacket.nFlags = pQuestData->dwFlags;
            tPacket.nState = 0;
            unsigned short nParam = 0;
            tPacket.nParam = nParam;
            void* pFlags = sub_000000014030DF30(pGame, pPlayer);
            if (!pQuestData->pfStatusFilter)
            {
                sub_0000000140366AA0(pQuestData, &tPacket.nState, pFlags);
                nParam = tPacket.nParam;
            }
            else
            {
                nQuestId = 0;
                tPacket.nState = pQuestData->pfStatusFilter(pQuestData, pPlayer, pGame->pQuestControl->pQuestFlags, pFlags, &nQuestId) == 1 ? nQuestId : 0;
            }

            if (pQuestData->eFilter == 1)
            {
                nParam = pQuestData->nMonstersLeft;
            }
            else if (pQuestData->eFilter == 36)
            {
                nParam = static_cast<unsigned short>(ACT5Q2_GetBarbsToBeRescued(pQuestData));
            }
            tPacket.nParam = nParam;
            tSend = tPacket;
        }
        SCMD_SendPacket0x5D(pClient, tSend);
    }
}
