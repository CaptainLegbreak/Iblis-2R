// Opens the portal to the Moo Moo Farm in the Rogue Encampment.
#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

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
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};


struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    int unk0x08;
    int unk0x0C;
    D2CoordStrc tStatic;                    // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
    };
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0x72];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};



D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppSourceUnit, int nObjectId, int nUnused, int bPermanent);   // 0x0000000140368700
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom);   // 0x000000014031FB80
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pDynamicPath->tStatic;
        return;
    }
    if (pUnit->pDynamicPath)
    {
        pCoord->nX = pUnit->pDynamicPath->nX;
        pCoord->nY = pUnit->pDynamicPath->nY;
        return;
    }
    pCoord->nX = 0;
    pCoord->nY = 0;
}

__forceinline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pSync)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundSync = pSync;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x0000000140281330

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
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, nQuest, nState);
}

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    return sub_0000000140281330(pQuestControl->pQuestFlags, nQuest, nState);
}

inline bool QUESTS_HasKilledLastBoss(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    if (pGame->nItemsTxtVersion == 1 && QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pPlayer), 26, 0))
        return true;
    return pGame->nItemsTxtVersion != 1 && QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pPlayer), 40, 0);
}

// D2GAME_OpenCowPortal (after Iblis-Codex, Source/D2Game/Quests/a1q4.cpp).
// 0x00000001403CF870
int sub_00000001403CF870(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!QUESTS_GetGlobalState(pGame, 4, 11) && QUESTS_HasKilledLastBoss(pGame, pUnit))
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (pRoom && DUNGEON_GetLevelIdFromRoom(pRoom) == 1)
        {
            D2ActiveRoomStrc* pFreeRoom = nullptr;
            D2CoordStrc tCoord;
            UNITS_GetCoords(pUnit, &tCoord);
            // The callee never reads its game (LTCG dropped it).
            QUESTS_GetFreePosition(nullptr, pRoom, &tCoord, 3, 0x400, &pFreeRoom);
            if (pFreeRoom && D2GAME_CreatePortalObject(pGame, pUnit, pFreeRoom, tCoord.nX, tCoord.nY, 39, nullptr, 60, 0, 0))
            {
                QUESTS_SetGlobalState(pGame, 4, 11);
                return 1;
            }
        }
    }
    SUNIT_AttachSound(pUnit, 21, pUnit);
    return 0;
}
