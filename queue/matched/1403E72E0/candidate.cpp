#include "D2Assert.h"

struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0xA8];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x80];
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuestId)
            return pQuest;
    }
    return nullptr;
}

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pData);
};

extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};
#pragma pack(push, 1)
struct D2GSPacketSrv50
{
    unsigned char nHeader;                  // 0x00
    unsigned short nQuestId;                // 0x01
    unsigned short nParams[6];              // 0x03
};
struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nNewState;                // 0x03
    unsigned short unk0x04;                 // 0x04
};
struct D2GSPacketSrv62
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int dwUnitId;                           // 0x02
    unsigned char nParam;                   // 0x06
};
#pragma pack(pop)
struct D2Act4Quest2Strc
{
    char p000[0x28];
    D2UnitStrc* pWarpedPlayer;              // 0x028
};
void LEVEL_WarpUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLevel, int nTile);   // 0x00000001402EDC10

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

template <typename T>
inline void CLIENTS_SendPacket(D2ClientStrc* pClient, T* pPacket)
{
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket + 1) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

inline void SCMD_SendInteractionTarget(D2ClientStrc* pClient, unsigned char nHeader, unsigned char nUnitType, int nUnitId, unsigned char nParam)
{
    D2GSPacketSrv62 tPacket;
    tPacket.nHeader = nHeader;
    tPacket.nUnitType = nUnitType;
    tPacket.dwUnitId = nUnitId;
    tPacket.nParam = nParam;
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline void SCMD_SendPacket0x5D(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket)
{
    D2GSPacketSrv5D tPacket = *pPacket;
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline void D2GAME_SendPacket0x50(D2ClientStrc* pClient, const D2GSPacketSrv50* pPacket)
{
    D2GSPacketSrv50 tPacket = *pPacket;
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline void ACT4Q2_WarpPlayerToFortress(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    LEVEL_WarpUnit(pGame, pPlayer, 103, 0);
    D2ClientStrc* pClient = UNITS_GetClient(pPlayer);
    D2GSPacketSrv5D tPacket = {};
    tPacket.nHeader = 0x5D;
    tPacket.nQuestId = 23;
    tPacket.nFlags = 1;
    SCMD_SendPacket0x5D(pClient, &tPacket);
}

// Sends a player who finished the act home: closes the interaction and warps to the fortress or shows the end of the game.
// Adapted from Iblis-Codex ACT4Q2_UnitIterate_WarpToTownEndGame (Source/D2Game/Quests/a4q2.cpp).
// 0x00000001403E72E0
int ACT4Q2_UnitIterate_WarpToTownEndGame(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    SCMD_SendInteractionTarget(UNITS_GetClient(pUnit), 0x62, 6, 0, 0);
    GetDataEx<D2Act4Quest2Strc>(QUESTS_GetQuestData(pGame, 23))->pWarpedPlayer = pUnit;
    if (QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pUnit), 26, 13))
    {
        ACT4Q2_WarpPlayerToFortress(pGame, pUnit);
    }
    else
    {
        D2GSPacketSrv50 tPacket = {};
        tPacket.nHeader = 0x50;
        tPacket.nQuestId = 23;
        D2GAME_SendPacket0x50(UNITS_GetClient(pUnit), &tPacket);
    }
    return 0;
}
