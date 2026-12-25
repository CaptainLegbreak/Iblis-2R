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

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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

struct D2ActsTxt
{
    int nTownLevelId;                       // 0x000
    char p004[0x88];
};
struct D2DataTablesStrc
{
    char p000[0x100];
    D2ActsTxt* pActsTxt;                    // 0x100
};
#pragma pack(push, 1)
struct D2GSPacketSrv61
{
    unsigned char nHeader;                  // 0x00
    unsigned char nMovie;                   // 0x01
};
struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nState;                   // 0x03
    unsigned short nExtra;                  // 0x04
};
#pragma pack(pop)

void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014031E670(D2GameStrc* pGame, D2UnitStrc* pPlayer, const unsigned short* pNpcIds, int nCount);   // 0x000000014031E670
void sub_00000001403CF610(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403CF610
extern const unsigned short g_00000001419F0800[6];   // 0x0000000141901790
extern const unsigned short g_00000001419EEA08[11];   // 0x00000001418FF998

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

inline void SCMD_SendPacket0x5D(D2ClientStrc* pClient, const D2GSPacketSrv5D& tPacket)
{
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline D2GSPacketSrv5D QUESTS_GetStatusPacket(unsigned char nQuestId, unsigned char nFlags)
{
    D2GSPacketSrv5D tPacket = {};
    tPacket.nHeader = 0x5D;
    tPacket.nQuestId = nQuestId;
    tPacket.nFlags = nFlags;
    return tPacket;
}

__forceinline bool GetState2(D2BitBufferStrc* p, int q, int s) { return QUESTRECORD_GetQuestState(p, q, s) != 0; }
// After Iblis-Codex QUESTS_ActChange_HirelingChangeAct (0x005467E0, Source/D2Game/Quests/QUESTS.CPP).
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x000000014031F470
void QUESTS_ActChange(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pVendor, int nNewLevel, int nOldLevel)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    const int nVendorType = pVendor ? pVendor->dwUnitType : 6;   // the 1.14d code goes on only when this is a monster; nothing reads it here any more
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    const D2ActsTxt* pActs = DATATBLS_GetTables(pGame->nItemsTxtVersion)->pActsTxt;
    if (pActs[1].nTownLevelId == nNewLevel && pActs[0].nTownLevelId == nOldLevel)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 7, 0))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 7, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 7, 13);
            QUESTS_UpdatePlayerFlags(pGame, pPlayer);
            SCMD_SendPacket0x61(UNITS_GetClient(pPlayer), 2);
            sub_000000014031E670(pGame, pPlayer, g_00000001419F0800, 6);
        }
        if (QUESTRECORD_GetQuestState(pQuestFlags, 6, 13) && QUESTRECORD_GetQuestState(pQuestFlags, 6, 0))
        {
            D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 6);
            if (pQuestData && pQuestData->bNotIntro)
            {
                D2QuestArgStrc tArgs;
                tArgs.pGame = pGame;
                tArgs.nEventType = 3;
                tArgs.nOldLevel = 1;
                tArgs.nNewLevel = 40;
                tArgs.pPlayer = pPlayer;
                if (pQuestData->pfCallback[3])
                    pQuestData->pfCallback[3](pQuestData, &tArgs);
            }
        }
        sub_00000001403CF610(pGame, pPlayer);
        return;
    }
    if (pActs[2].nTownLevelId == nNewLevel && pActs[1].nTownLevelId == nOldLevel)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 15, 0))
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 10, 0))
            {
                QUESTS_DeleteItem(pGame, pPlayer, 0x20747368);
                QUESTS_DeleteItem(pGame, pPlayer, 0x20706976);
                QUESTS_DeleteItem(pGame, pPlayer, 0x2066736D);
                QUESTS_DeleteItem(pGame, pPlayer, 0x20317274);
                QUESTRECORD_SetQuestState(pQuestFlags, 10, 0);
                QUESTRECORD_SetQuestState(pQuestFlags, 10, 13);
            }
            QUESTRECORD_SetQuestState(pQuestFlags, 15, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 15, 13);
            sub_000000014031E670(pGame, pPlayer, g_00000001419EEA08, 11);
            QUESTS_UpdatePlayerFlags(pGame, pPlayer);
            SCMD_SendPacket0x61(UNITS_GetClient(pPlayer), 3);
        }
        return;
    }
    if (pActs[4].nTownLevelId == nNewLevel && pActs[3].nTownLevelId == nOldLevel)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 28, 0))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 28, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 28, 13);
            sub_000000014031E670(pGame, pPlayer, g_00000001419EEA08, 11);
            QUESTS_UpdatePlayerFlags(pGame, pPlayer);
            D2ClientStrc* pClient = UNITS_GetClient(pPlayer);
            SCMD_SendPacket0x5D(pClient, QUESTS_GetStatusPacket(23, 2));
            SCMD_SendPacket0x61(pClient, 5);
        }
    }
}
