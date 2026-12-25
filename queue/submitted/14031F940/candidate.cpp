#include "D2Assert.h"

struct D2ItemDataStrc;
struct D2MonsterDataStrc;
struct RefCount_140236970;
struct D2ActiveRoomStrc;
struct D2DataTablesStrc;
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

struct Inventory;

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
    void* pTimer;                           // 0x018
    int dwTick;                             // 0x020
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
    D2DrlgActStrc** ppAct;                  // 0x190
    char p198[0x10];
    D2SeedStrc pGameSeed;                   // 0x1A8
    char p1B0[0x2028];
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
    int mode;                          // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2ItemDataStrc* pItemData;          // 0x010
        D2MonsterDataStrc* pMonsterData;    // 0x010
    };
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x50];
    Inventory* pInventory;                  // 0x090
    Inventory* pSharedInventory;            // 0x098
    RefCount_140236970* pInventoryRep;      // 0x0A0
    char p0A8[0xA];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x18];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x38];
    unsigned int dwDropItemCode;            // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                // 0x128
    char p12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    int nEventType;                             // 0x008
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    void* pUnk20;                           // 0x020
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
        int nOldLevel;                      // 0x028
    };
    union
    {
        unsigned short nMessageIndex;       // 0x030
        int nNewLevel;                      // 0x030
    };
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
    unsigned char nAct;                     // 0x010
    bool bNotIntro;                         // 0x011
    bool bActive;                           // 0x012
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
    void* pfStatusFilter;                   // 0x2F8
    void* pfActiveFilter;                   // 0x300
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

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

struct D2OptionalBoolStrc
{
    unsigned char nValue;                   // 0x00
    bool bHasValue;                         // 0x01

    D2OptionalBoolStrc() : bHasValue(false) {}
    D2OptionalBoolStrc(unsigned char n)
    {
        bHasValue = true;
        nValue = n;
    }
};

void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nCode, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs the same object under the type this unit uses

inline void QUESTS_DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    QUESTS_DeleteItemEx(pGame, pPlayer, dwCode, D2OptionalBoolStrc());
}

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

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

#pragma pack(push, 1)
struct D2GSPacketSrv61
{
    unsigned char nHeader;                  // 0x00
    unsigned char nMovie;                   // 0x01
};
#pragma pack(pop)

void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014031E670(D2GameStrc* pGame, D2UnitStrc* pPlayer, const unsigned short* pNpcIds, int nCount);   // 0x000000014031E670
extern const unsigned short g_00000001419012E0[7];   // 0x00000001419012E0

inline void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    sub_00000001403130A0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pQuestFlags);
}

inline void SCMD_SendPacket0x61(D2ClientStrc* pClient, unsigned char nMovie)
{
    const D2GSPacketSrv61 tPacket = { 0x61, nMovie };
    CLIENTS_SendPacket(pClient, &tPacket);
}

// The movie at the end of an act. The number comes in as an argument, but the link put in 4, the one value it saw.
inline void QUESTS_SendMovie(D2UnitStrc* pPlayer, int nMovie)
{
    SCMD_SendPacket0x61(UNITS_GetClient(pPlayer), 4);
}

// Ends act 3 for a player who goes on to the next act: its quest items go, and its last quest and the act count as done.
// 0x000000014031F940
void sub_000000014031F940(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nMovie)
{
    const int nMovieId = nMovie;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 23, 0))
        return;
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
    {
        QUESTS_DeleteItem(pGame, pPlayer, 0x20796571);
        QUESTS_DeleteItem(pGame, pPlayer, 0x20726871);
        QUESTS_DeleteItem(pGame, pPlayer, 0x20726271);
        QUESTS_DeleteItem(pGame, pPlayer, 0x20316671);
        QUESTS_DeleteItem(pGame, pPlayer, 0x20326671);
        QUESTRECORD_SetQuestState(pQuestFlags, 18, 0);
        QUESTRECORD_SetQuestState(pQuestFlags, 18, 13);
    }
    QUESTRECORD_SetQuestState(pQuestFlags, 23, 0);
    QUESTRECORD_SetQuestState(pQuestFlags, 23, 13);
    sub_000000014031E670(pGame, pPlayer, g_00000001419012E0, 7);
    QUESTS_UpdatePlayerFlags(pGame, pPlayer);
    QUESTS_SendMovie(pPlayer, nMovieId);
}
