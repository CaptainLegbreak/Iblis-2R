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
struct BlzIntHashTable;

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
    char p21E0[0x15480];
    int bPandemoniumPortal[3];              // 0x17660
    char p1766C[0x4C4];
    BlzIntHashTable* tPortals[1];           // 0x17B30
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2ObjectDataStrc
{
    char p000[0x8];
    unsigned char nInteractType;            // 0x08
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
        D2ObjectDataStrc* pObjectData;      // 0x010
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

inline D2ObjectDataStrc* UNITS_GetObjectData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pObjectData;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline int PANDEMONIUM_PickLevel(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const unsigned int nRoll = SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 3;
    if (nRoll == 0)
    {
        if (!pGame->bPandemoniumPortal[0])
            return 133;
        return pGame->bPandemoniumPortal[1] ? 135 : 134;
    }
    if (nRoll == 1)
    {
        if (!pGame->bPandemoniumPortal[1])
            return 134;
        return !pGame->bPandemoniumPortal[2] ? 135 : 133;
    }
    if (!pGame->bPandemoniumPortal[2])
        return 135;
    return pGame->bPandemoniumPortal[0] ? 134 : 133;
}

inline int IsMissing(D2GameStrc* pGame, int i) { return pGame->bPandemoniumPortal[i] == 0; }
inline int IsMissing2(int i) { return i == 0; }
// D2GAME_OpenPandemoniumPortal: opens a portal in Harrogath to one of the three levels that has none yet.
// 0x00000001403CFB40
int sub_00000001403CFB40(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nMissing = (pGame->bPandemoniumPortal[0] ? 0 : 1) + (pGame->bPandemoniumPortal[1] ? 0 : 1) + (pGame->bPandemoniumPortal[2] ? 0 : 1);
    if (nMissing > 0)
    {
        const int nLevelId = PANDEMONIUM_PickLevel(pGame, pUnit);
        if (pRoom && DUNGEON_GetLevelIdFromRoom(pRoom) == 109 && pGame->nSlot == 2)
        {
            D2ActiveRoomStrc* pFreeRoom = nullptr;
            D2CoordStrc tCoord;
            UNITS_GetCoords(pUnit, &tCoord);
            // The callee never reads its game (LTCG dropped it).
            QUESTS_GetFreePosition(nullptr, pRoom, &tCoord, 3, 0x400, &pFreeRoom);
            if (pFreeRoom && D2GAME_CreatePortalObject(pGame, pUnit, pFreeRoom, tCoord.nX, tCoord.nY, nLevelId, reinterpret_cast<D2UnitStrc**>(&pFreeRoom), 60, 0, 0))
            {
                // The portal comes back in the room's variable.
                D2UnitStrc* pPortal = reinterpret_cast<D2UnitStrc*>(pFreeRoom);
                if (pPortal)
                    UNITS_GetObjectData(pPortal)->nInteractType = static_cast<unsigned char>(nLevelId);
                if (nLevelId == 133)
                    pGame->bPandemoniumPortal[0] = 1;
                else if (nLevelId == 134)
                    pGame->bPandemoniumPortal[1] = 1;
                else if (nLevelId == 135)
                    pGame->bPandemoniumPortal[2] = 1;
                return 1;
            }
        }
    }
    SUNIT_AttachSound(pUnit, 21, pUnit);
    return 0;
}
