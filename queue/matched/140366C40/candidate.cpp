#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2CoordStrc
{
    int nX;                                 // 0x000
    int nY;                                 // 0x004
};

struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
    char p008[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x020
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x000
    char p008[0x8];
    D2CoordStrc tCoord;                     // 0x010
};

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
    char p018[0xC];
    D2SeedStrc pSeed;                       // 0x024
    unsigned char nFX;                      // 0x02C
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    int dwLadder;                           // 0x108
    char p10C[0x64];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    char p180[0x10];
    D2DrlgActStrc** actII;                  // 0x190
    char p198[0x2040];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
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
    int nAnimMode;                          // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x72];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x18];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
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
    void* pfFilter;                   // 0x2F8
    void* pfActiveFilter;                   // 0x300
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same objects under the type names this unit uses

// 0x000000014165ABB0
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

struct D2ClientStrc
{
    int nClientId;                          // 0x000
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
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10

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
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket + 1) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
    }
}

#pragma pack(push, 1)
struct D2GSPacketSrv50
{
    unsigned char nHeader;                  // 0x00
    unsigned short nQuestId;                // 0x01
    unsigned short nParams[6];              // 0x03
};
struct D2GSPacketSrv52
{
    unsigned char nHeader;                  // 0x00
    unsigned char pQuestList[41];           // 0x01
};
#pragma pack(pop)
struct D2Act1Quest1Strc
{
    char p000[0x88];
    unsigned short nMonstersLeft;           // 0x088
};
struct D2Act5Quest2Strc
{
    char p000[0x86];
    bool abWaveRescued[3];                  // 0x086
    char p089[0x1B];
    int nBarbsInWaves;                      // 0x0A4
    int nBarbsRescued;                      // 0x0A8
    int nBarbsLost;                         // 0x0AC
};
struct D2DrlgStrc
{
    char p000[0x120];
    int nStaffTombLevel;                    // 0x120
};
struct D2DrlgActStrc
{
    char p000[0x70];
    D2DrlgStrc* pDrlg;                      // 0x070
};
typedef bool (*QuestStatusFilter)(D2QuestDataStrc* pQuestData, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus);
struct Target_14035EB80;
struct PayloadRef;
void sub_000000014035E2F0(Target_14035EB80* pClient, void* pUnused, unsigned char nType, unsigned int nArg, PayloadRef* pPayload);   // 0x000000014035E2F0
void sub_0000000140366AA0(D2QuestDataStrc* pQuestData, unsigned char* pStatus, D2BitBufferStrc* pQuestFlags);   // 0x0000000140366AA0

inline void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pUnit);
    // the second argument is never read and the link removed it, so its value here is not known
    sub_000000014035E2F0(reinterpret_cast<Target_14035EB80*>(UNITS_GetClient(pUnit)), nullptr, 6, 0, reinterpret_cast<PayloadRef*>(pQuestFlags));
}

inline unsigned short ACT1Q1_GetMonstersToBeKilled(D2QuestDataStrc* pQuestData)
{
    return GetDataEx<D2Act1Quest1Strc>(pQuestData)->nMonstersLeft;
}

inline unsigned short ACT5Q2_GetBarbsToBeRescued(D2QuestDataStrc* pQuestData)
{
    D2Act5Quest2Strc* pQuestDataEx = GetDataEx<D2Act5Quest2Strc>(pQuestData);
    int nBarbs = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (!pQuestDataEx->abWaveRescued[i])
            nBarbs += 5;
    }
    nBarbs += pQuestDataEx->nBarbsInWaves - pQuestDataEx->nBarbsRescued - pQuestDataEx->nBarbsLost;
    if (nBarbs < 0)
        nBarbs = 0;
    return nBarbs;
}

inline int DUNGEON_GetHoradricStaffTombLevelId(D2DrlgActStrc* pAct)
{
    if (!pAct->pDrlg)
        return 0;
    return pAct->pDrlg->nStaffTombLevel;
}

template <typename T>
inline void CLIENTS_SendPacketCopy(D2ClientStrc* pClient, const T* pPacket)
{
    T tPacket = *pPacket;
    CLIENTS_SendPacket(pClient, &tPacket);
}

template <typename T>
inline void CLIENTS_SendPacketValue(D2ClientStrc* pClient, T tPacket)
{
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline D2GSPacketSrv52 QUESTS_GetStatus(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2GSPacketSrv52 tStatus = { 0x52 };
    D2_ASSERT(pGame->pQuestControl);
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pUnit);
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        D2_ASSERT(static_cast<unsigned int>(pQuest->id) <= 40);
        if (pQuest->nState)
        {
            if (!pQuest->pfFilter)
            {
                sub_0000000140366AA0(pQuest, &tStatus.pQuestList[pQuest->nQuest], pQuestFlags);
            }
            else
            {
                unsigned char nStatus = 0;
                if (reinterpret_cast<QuestStatusFilter>(pQuest->pfFilter)(pQuest, pUnit, pGame->pQuestControl->pQuestFlags, pQuestFlags, &nStatus))
                    tStatus.pQuestList[pQuest->nQuest] = nStatus;
            }
        }
    }

    return tStatus;
}

// Sends a player the state of every quest, and the counts that three of them show.
// Adapted from Iblis-Codex QUESTS_StatusCallback (Source/D2Game/Quests/QUESTS.CPP).
// 0x0000000140366C40
void QUESTS_StatusCallback(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused)
{
    QUESTS_UpdatePlayerFlags(pGame, pUnit);
    D2ClientStrc* pClient = UNITS_GetClient(pUnit);
    D2GSPacketSrv52 tPacket52 = QUESTS_GetStatus(pGame, pUnit);
    bool bSendPacket0x50 = false;
    D2GSPacketSrv50 tPacket50 = {};
    if (tPacket52.pQuestList[1])
    {
        if (D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 1))
        {
            bSendPacket0x50 = true;
            tPacket50.nParams[0] = ACT1Q1_GetMonstersToBeKilled(pQuest);
        }
    }
    if (tPacket52.pQuestList[36])
    {
        if (D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 32))
        {
            bSendPacket0x50 = true;
            tPacket50.nParams[2] = ACT5Q2_GetBarbsToBeRescued(pQuest);
        }
    }
    D2BitBufferStrc* pPlayerFlags = sub_000000014030DF30(pGame, pUnit);
    if ((QUESTRECORD_GetQuestState(pPlayerFlags, 12, 0) || QUESTRECORD_GetQuestState(pPlayerFlags, 12, 13)) && pGame->actII[1])
    {
        bSendPacket0x50 = true;
        tPacket50.nParams[1] = DUNGEON_GetHoradricStaffTombLevelId(pGame->actII[1]) - 66;
    }
    if (bSendPacket0x50)
    {
        tPacket50.nHeader = 0x50;
        tPacket50.nQuestId = 1;
        CLIENTS_SendPacketCopy(pClient, &tPacket50);
    }
    CLIENTS_SendPacket(pClient, &tPacket52);
}
