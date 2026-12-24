#include "D2Assert.h"

struct D2ItemDataStrc;
struct RefCount_14027D6D0;
struct D2ActiveRoomStrc;
struct D2TxtRecord_000000014029C050;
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
    D2DrlgActStrc** ppAct;                  // 0x190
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
    int mode;                          // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2ItemDataStrc* pItemData;          // 0x010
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
    RefCount_14027D6D0* pInventoryRep;      // 0x0A0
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
    unsigned int dwFlags128;                // 0x128
    char p12C[0x2C];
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
    void* pfStatusFilter;                   // 0x2F8
    void* pfActiveFilter;                   // 0x300
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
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

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % nMax;
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
    }
    return 0;
}

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline int PATH_GetX(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosX : 0;
}

inline int PATH_GetY(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosY : 0;
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetX(pUnit->pDynamicPath);
        return 0;
    }
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetY(pUnit->pDynamicPath);
        return 0;
    }
}

D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nId);   // 0x000000014029C050

struct D2TxtRecord_000000014029C050
{
    char p000[0x98];
    unsigned int dwFrameCnt[8];             // 0x098
};

struct D2ActiveRoomInfoStrc;
struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2ActiveRoomInfoStrc
{
    char p000[0x90];
    D2LevelStrc* pLevel;                    // 0x090
};
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2ActiveRoomInfoStrc* data;        // 0x018
    char p020[0x88];
    D2UnitStrc* pUnitFirst;                 // 0x0A8
};
struct D2Act1Quest4Strc
{
    char p000[0x88];
    int nObjectUpdateInvocations;           // 0x088
    char p08C[0x8];
    int nGoldPiles;                         // 0x094
    bool bWirtsBodyInitialized;             // 0x098
    bool bChangePortalOutsideTown;          // 0x099
    bool bChangePortalInTown;               // 0x09A
};
struct D2Act1Quest5Strc
{
    char p000[0x118];
    bool bCountessKilled;                   // 0x118
    bool bDeathMissilesCreated;             // 0x119
};
struct D2Act3Quest2Strc
{
    bool bSewerStairsInitialized;           // 0x000
    char p001[0x3];
    int nSewerStairsObjectGUID;             // 0x004
    int nSewerStairsObjectMode;             // 0x008
};
struct D2Act3Quest6Strc
{
    char p000[0xC];
    int nHellGatePortalObjectMode;          // 0x00C
    int nMephistoBridgeObjectMode;          // 0x010
};
struct D2Act5Quest2Strc
{
    char p000[0xEC];
    int nPortalGUIDs[3];                    // 0x0EC
    char p0F8[0x4];
    int nPortalUpdateInvocations[3];        // 0x0FC
    bool bGroupDone[3];                     // 0x108
    bool bChangeToSpecialObjectMode[3];     // 0x10B
};
struct D2Act5Quest3Strc
{
    char p000[0x9C];
    int nNihlathakMonsterInTownGUID;        // 0x09C
    char p0A0[0x4];
    bool bFrozenAnyaObjectSpawned;          // 0x0A4
    char p0A5[0x3];
    int nFrozenDrehyaObjectGUID;            // 0x0A8
    char p0AC[0x1];
    bool bChangePortalOutsideTown;          // 0x0AD
    bool bChangePortalInTown;               // 0x0AE
    char p0AF[0x2D];
    int nObjectUpdateInvocations;           // 0x0DC
};
struct D2Act5Quest4Strc
{
    char p000[0x87];
    bool bNeedsToOpenPortal;                // 0x087
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
int sub_00000001402CACE0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CACE0
D2UnitStrc* DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x000000014032CE10
// iblis: differs the new item comes back here; the callers that throw it away declare it void
void* sub_00000001403767C0(int nType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nAllocFlags, int nMode, int nArg9, void* pArg10);   // 0x00000001403767C0
void* sub_0000000140430680(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode, int nRings, short nFlags);   // 0x0000000140430680
void sub_0000000140434790(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140434790
void sub_000000014040ECA0(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x000000014040ECA0
void sub_0000000140425C60(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140425C60
void sub_0000000140436170(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x0000000140436170
void sub_000000014038D690(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x000000014038D690
void sub_00000001403896E0(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x00000001403896E0
// iblis: differs the same object, seen through the types this unit names
bool sub_000000014038C1D0(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x000000014038C1D0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001404295F0(D2QuestDataStrc* pQuestData, void* pQuestDataEx);   // 0x00000001404295F0
// iblis: differs the same object, seen through the types this unit names

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl);
    return &pGame->pQuestControl->pSeed;
}

inline int OBJECTS_RollRandomNumber(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin);
}

inline void QUESTS_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, int nFrame)
{
    Event(pGame, pUnit, nType, nFrame, nullptr, 0, 0, 0);
}

inline void ACT1Q4_UpdatePortalInTown(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    switch (pUnit->mode)
    {
    case 1:
        UNITS_ChangeAnimMode(pUnit, 2);
        break;
    case 2:
    {
        D2Act1Quest4Strc* pQuestDataEx = GetDataEx<D2Act1Quest4Strc>(pQuestData);
        if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) == 1)
        {
            ++pQuestDataEx->nObjectUpdateInvocations;
            if (pQuestDataEx->nObjectUpdateInvocations > 5)
                pQuestDataEx->bChangePortalInTown = true;
            if (pQuestDataEx->bChangePortalInTown)
                UNITS_ChangeAnimMode(pUnit, 3);
        }
        else if (pQuestDataEx->bChangePortalOutsideTown)
            UNITS_ChangeAnimMode(pUnit, 3);
        break;
    }
    case 3:
        UNITS_ChangeAnimMode(pUnit, 4);
        break;
    }
    QUESTS_SetEvent(pQuestData->pGame, pUnit, 7, pQuestData->pGame->dwGameFrame + 25);
}

inline void ACT5Q2_UpdatePortalMode(D2QuestDataStrc* pQuestData, D2UnitStrc* pPortal)
{
    D2Act5Quest2Strc* pQuestDataEx = GetDataEx<D2Act5Quest2Strc>(pQuestData);
    for (int i = 0; i < 3; ++i)
    {
        if (pPortal->id == pQuestDataEx->nPortalGUIDs[i])
        {
            switch (pPortal->mode)
            {
            case 1:
                UNITS_ChangeAnimMode(pPortal, 2);
                break;
            case 2:
                if (pQuestDataEx->bGroupDone[i] == true)
                    ++pQuestDataEx->nPortalUpdateInvocations[i];
                if (pQuestDataEx->nPortalUpdateInvocations[i] > 5)
                    pQuestDataEx->bChangeToSpecialObjectMode[i] = true;
                if (pQuestDataEx->bChangeToSpecialObjectMode[i])
                    UNITS_ChangeAnimMode(pPortal, 3);
                break;
            case 3:
                UNITS_ChangeAnimMode(pPortal, 4);
                break;
            }
            QUESTS_SetEvent(pQuestData->pGame, pPortal, 7, pQuestData->pGame->dwGameFrame + 25);
            return;
        }
    }
}

inline void ACT5Q3_UpdateDrehyaPortalMode(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    switch (pUnit->mode)
    {
    case 1:
        UNITS_ChangeAnimMode(pUnit, 2);
        break;
    case 2:
    {
        D2Act5Quest3Strc* pQuestDataEx = GetDataEx<D2Act5Quest3Strc>(pQuestData);
        if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) == 109)
        {
            ++pQuestDataEx->nObjectUpdateInvocations;
            if (pQuestDataEx->nObjectUpdateInvocations > 5)
                pQuestDataEx->bChangePortalInTown = true;
            if (pQuestDataEx->bChangePortalInTown)
                UNITS_ChangeAnimMode(pUnit, 3);
        }
        else if (pQuestDataEx->bChangePortalOutsideTown)
            UNITS_ChangeAnimMode(pUnit, 3);
        break;
    }
    case 3:
        UNITS_ChangeAnimMode(pUnit, 4);
        break;
    }
    QUESTS_SetEvent(pQuestData->pGame, pUnit, 7, pQuestData->pGame->dwGameFrame + 25);
}

inline void ACT3Q6_UpdateHellGatePortal(D2QuestDataStrc* pQuestData, D2UnitStrc* pObject)
{
    D2Act3Quest6Strc* pQuestDataEx = GetDataEx<D2Act3Quest6Strc>(pQuestData);
    if (pQuestDataEx->nHellGatePortalObjectMode == 2)
    {
        const int nMode = pObject->mode;
        if (nMode == 2)
            return;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pObject);
        D2_ASSERT(pRoom);
        for (D2UnitStrc* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
        {
            if (pUnit->dwUnitType == 0 && static_cast<unsigned int>(sub_00000001402CACE0(pUnit, pObject)) < 18)
            {
                if (nMode == 0)
                {
                    pQuestDataEx->nMephistoBridgeObjectMode = 2;
                    UNITS_ChangeAnimMode(pObject, 1);
                }
                else if (nMode == 1)
                {
                    pQuestDataEx->nMephistoBridgeObjectMode = 2;
                    UNITS_ChangeAnimMode(pObject, 2);
                }
                QUESTS_SetEvent(pQuestData->pGame, pObject, 7, pQuestData->pGame->dwGameFrame + 24);
                return;
            }
        }
    }
    QUESTS_SetEvent(pQuestData->pGame, pObject, 7, pQuestData->pGame->dwGameFrame + 24);
}

inline void ACT1Q4_DropWirtsBodyGold(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    D2Act1Quest4Strc* pQuestDataEx = GetDataEx<D2Act1Quest4Strc>(pQuestData);
    if (!pQuestDataEx->bWirtsBodyInitialized)
    {
        pQuestDataEx->bWirtsBodyInitialized = true;
        pQuestDataEx->nGoldPiles = OBJECTS_RollRandomNumber(QUESTS_GetGlobalSeed(pQuestData->pGame), 10, 20);
        pUnit->dwDropItemCode = 0x20646C67;
    }
    if (pQuestDataEx->nGoldPiles)
    {
        int nItemLevel = 0;
        if (DropItem(pQuestData->pGame, pUnit, 2, &nItemLevel, nullptr, -1, 0))
        {
            --pQuestDataEx->nGoldPiles;
            if (pQuestDataEx->nGoldPiles > 0)
                QUESTS_SetEvent(pQuestData->pGame, pUnit, 7, pQuestData->pGame->dwGameFrame + 10);
        }
    }
}

inline void ACT3Q2_OpenSewerStairs(D2QuestDataStrc* pQuestData)
{
    D2Act3Quest2Strc* pQuestDataEx = GetDataEx<D2Act3Quest2Strc>(pQuestData);
    if (pQuestDataEx->bSewerStairsInitialized == true)
    {
        D2UnitStrc* pStairs = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nSewerStairsObjectGUID);
        if (!pStairs)
        {
            pQuestDataEx->nSewerStairsObjectMode = 2;
            return;
        }
        UNITS_ChangeAnimMode(pStairs, pQuestDataEx->nSewerStairsObjectMode);
        if (pQuestDataEx->nSewerStairsObjectMode != 2)
        {
            pQuestDataEx->nSewerStairsObjectMode = 2;
            D2TxtRecord_000000014029C050* pRecord = sub_000000014029C050(pQuestData->pGame->nItemsTxtVersion, pStairs->dwClassId);
            QUESTS_SetEvent(pQuestData->pGame, pStairs, 1, (pRecord->dwFrameCnt[1] >> 8) + pQuestData->pGame->dwGameFrame);
        }
    }
}

inline void ACT5Q3_RemoveNihlathakFromTown(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
    if (!pQuestData)
        return;
    D2UnitStrc* pNihlathak = SUNIT_GetServerUnit(pQuestData->pGame, 1, GetDataEx<D2Act5Quest3Strc>(pQuestData)->nNihlathakMonsterInTownGUID);
    if (pNihlathak)
        sub_00000001403896E0(pQuestData, pNihlathak);
}

inline void ACT5Q4_RetryDrehyaPortal(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 34);
    if (!pQuestData || !GetDataEx<D2Act5Quest4Strc>(pQuestData)->bNeedsToOpenPortal)
        return;
    if (!sub_000000014038C1D0(pQuestData, pUnit))
        QUESTS_SetEvent(pGame, pUnit, 7, pGame->dwGameFrame + 12);
}

inline void ACT5Q3_SpawnFrozenDrehya(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
    if (!pQuestData || !pQuestData->bNotIntro)
        return;
    D2Act5Quest3Strc* pQuestDataEx = GetDataEx<D2Act5Quest3Strc>(pQuestData);
    if (pQuestDataEx->bFrozenAnyaObjectSpawned)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2UnitStrc* pFrozenDrehya = static_cast<D2UnitStrc*>(sub_00000001403767C0(2, 558, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), pGame, pRoom, 1, 0, 0, nullptr));
    if (pFrozenDrehya)
    {
        pFrozenDrehya->dwFlagEx |= 0x3000000;
        pQuestDataEx->bFrozenAnyaObjectSpawned = true;
        pQuestDataEx->nFrozenDrehyaObjectGUID = pFrozenDrehya->id;
    }
    else
        QUESTS_SetEvent(pQuestData->pGame, pUnit, 7, pQuestData->pGame->dwGameFrame + 25);
}

inline void ACT1Q5_SpawnChestMissilesAndEvent(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    D2Act1Quest5Strc* pQuestDataEx = GetDataEx<D2Act1Quest5Strc>(pQuestData);
    sub_00000001404295F0(pQuestData, pQuestDataEx);
    if (pQuestDataEx->bCountessKilled && !pQuestDataEx->bDeathMissilesCreated)
        QUESTS_SetEvent(pQuestData->pGame, pUnit, 7, pQuestData->pGame->dwGameFrame + 10);
}

// After Iblis-Codex QUESTS_ObjectEvents (0x005449E0, Source/D2Game/Quests/QUESTS.CPP).
// 0x0000000140368B70
void QUESTS_ObjectEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nClassId;
    D2ActiveRoomStrc* pRoom;
    if (!pUnit)
    {
        nClassId = -1;
        pRoom = UNITS_GetRoom(pUnit);
    }
    else
    {
        nClassId = pUnit->dwClassId;
        pRoom = UNITS_GetRoom(pUnit);
    }
    switch (nClassId)
    {
    case 131:
        if (pRoom)
        {
            if (pUnit->mode == 1)
                UNITS_ChangeAnimMode(pUnit, 2);
            switch (DUNGEON_GetLevelIdFromRoom(pRoom))
            {
            case 108:
                sub_0000000140434790(pGame, pUnit);
                break;
            case 76:
                sub_0000000140430680(pGame, pUnit, 301, 1, -1, 0);
                break;
            }
        }
        break;
    case 122:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 11))
            sub_000000014040ECA0(pQuestData, pUnit);
        break;
    case 26:
        sub_0000000140425C60(pGame, pUnit);
        break;
    case 189:
    {
        const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
        if (!DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId))
        {
            if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4))
                ACT1Q4_UpdatePortalInTown(pQuestData, pUnit);
        }
        else if (nLevelId != 109 && nLevelId < 113)
        {
            if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 32))
                ACT5Q2_UpdatePortalMode(pQuestData, pUnit);
        }
        else
        {
            if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 33))
                ACT5Q3_UpdateDrehyaPortalMode(pQuestData, pUnit);
        }
        break;
    }
    case 268:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4))
            ACT1Q4_DropWirtsBodyGold(pQuestData, pUnit);
        break;
    case 367:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 16))
            ACT3Q2_OpenSewerStairs(pQuestData);
        break;
    case 341:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 20))
            ACT3Q6_UpdateHellGatePortal(pQuestData, pUnit);
        break;
    case 376:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 24))
            sub_0000000140436170(pQuestData, pUnit);
        break;
    case 474:
    case 475:
    case 476:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35))
            sub_000000014038D690(pQuestData, pUnit);
        break;
    case 461:
        ACT5Q3_RemoveNihlathakFromTown(pGame);
        break;
    case 459:
        ACT5Q4_RetryDrehyaPortal(pGame, pUnit);
        break;
    case 460:
        ACT5Q3_SpawnFrozenDrehya(pGame, pUnit);
        break;
    case 371:
        if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 5))
            ACT1Q5_SpawnChestMissilesAndEvent(pQuestData, pUnit);
        break;
    }
}
