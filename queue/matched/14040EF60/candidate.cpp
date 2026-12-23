#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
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
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
    int dwInteractId;                       // 0x0F8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
    char p168[0x55];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2Act2Quest4Strc
{
    char p000[0x10];
    bool bJerhynStartInitialized;           // 0x010
    bool bJerhynPalaceInitialized;          // 0x011
    char p012[0x1];
    bool bJerhynTeleportedToPalace;         // 0x013
    char p014[0x1];
    bool bHaremBlockerInitialized;          // 0x015
    bool abJerhynHaremWalk[2];              // 0x016
    bool bJerhynInPalace;                   // 0x018
    bool bJerhynCoordinatesStored;          // 0x019
    char p01A[0x2];
    bool bGuardAtPost;                      // 0x01C
    bool bGuardSteppedAside;                // 0x01D
    bool bPlayerCloseToHaremBlocker;        // 0x01E
    char p01F[0x1];
    int nPlayerCloseToHaremBlockerGUID;     // 0x020
    D2CoordStrc tHaremBlockerCoords;        // 0x024
    D2CoordStrc tJerhynCoords;              // 0x02C
    char p034[0x8];
    int nHaremBlockerGUID;                  // 0x03C
    int nJerhynGUID;                        // 0x040
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                 // 0x310
};
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x0000000140378CE0
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x00000001402CA820
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    union { D2CoordStrc tCoord; struct { int nX; int nY; }; };// 0x010
};
int sub_000000014040EEA0(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x000000014040EEA0
void sub_000000014042CA70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014042CA70
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int nArg7, int nMaxDistance, int nArg9);   // 0x00000001402ACDB0
// iblis: differs the same objects under the type names this unit uses
int Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0
// iblis: differs it returns whether the unit was placed, which this caller tests; the other callers drop the result

struct UnitLists_140377260
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    UnitLists_140377260* pLists = reinterpret_cast<UnitLists_140377260*>(pGame);
    switch (nUnitType)
    {
    case 0:
        return &pLists->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pLists->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pLists->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pLists->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pLists->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2Act2Quest4Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act2Quest4Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    if (!pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
    }
    return nullptr;
}

__forceinline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_00000001402CA820(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline D2ActiveRoomStrc* COLLISION_GetFreeCoordinates(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask)
{
    return FreeCoordinatesImpl(pRoom, pCoord, nullptr, nSize, nMask, nMask, 0, 50, 1);
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (D2DynamicPathStrc* pPath = pUnit->pDynamicPath)
        {
            pCoord->nY = pPath->wPosY;
            pCoord->nX = pPath->wPosX;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}



inline bool ACT2Q6_IsJerhynTalkDone(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    if (!pQuestData || !pQuestData->bNotIntro || pQuestData->fState >= 2)
        return true;
    return false;
}

inline bool ACT2Q6_IsAwaitingJerhynTalk(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    return pQuestData && pQuestData->bNotIntro && pQuestData->fState == 1;
}

// ACT2Q4_GetAndUpdatePalaceNpcState (1.14d, body from Iblis-Codex): walks Jerhyn to the harem.
// 0x000000014040EF60
void sub_000000014040EF60(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pContinueAi, int* pIdle)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    D2Act2Quest4Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (!pQuestData || !pQuestData->bNotIntro || !pQuestDataEx->bJerhynPalaceInitialized || QUESTS_GetGlobalState(pGame, 12, 13)
        || QUESTS_GetGlobalState(pGame, 14, 13) || ACT2Q6_IsJerhynTalkDone(pGame) || pQuestDataEx->bJerhynInPalace)
    {
        *pContinueAi = 1;
        *pIdle = 0;
        return;
    }
    if (ACT2Q6_IsAwaitingJerhynTalk(pGame))
        pQuestDataEx->abJerhynHaremWalk[0] = true;
    if (pQuestDataEx->abJerhynHaremWalk[0] != 1)
    {
        *pContinueAi = 1;
        *pIdle = 0;
        return;
    }
    if (!pQuestDataEx->abJerhynHaremWalk[1] || pQuestDataEx->bJerhynTeleportedToPalace)
    {
        pQuestDataEx->bPlayerCloseToHaremBlocker = false;
        pQuestDataEx->nPlayerCloseToHaremBlockerGUID = 0;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback>(sub_000000014040EEA0));
        int nIdle;
        if (pQuestDataEx->bPlayerCloseToHaremBlocker)
        {
            sub_000000014042CA70(pGame, pUnit, pQuestDataEx->tHaremBlockerCoords.nX, pQuestDataEx->tHaremBlockerCoords.nY);
            pQuestDataEx->abJerhynHaremWalk[0] = false;
            pQuestDataEx->abJerhynHaremWalk[1] = true;
            nIdle = 0;
        }
        else
            nIdle = 1;
        *pContinueAi = 0;
        *pIdle = nIdle;
        return;
    }
    *pContinueAi = 0;
    *pIdle = 1;
    if (pQuestDataEx->bHaremBlockerInitialized != 1)
        return;
    if (sub_0000000140413400(pUnit, pQuestDataEx->tHaremBlockerCoords.nX, pQuestDataEx->tHaremBlockerCoords.nY) <= 2)
    {
        D2UnitStrc* pHaremBlocker = SUNIT_GetServerUnit(pGame, 2, pQuestDataEx->nHaremBlockerGUID);
        if (!pHaremBlocker)
        {
            *pContinueAi = 0;
            *pIdle = 1;
            return;
        }
        D2CoordStrc tCoord;
        UNITS_GetCoords(pHaremBlocker, &tCoord);
        tCoord.nX += 4;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pHaremBlocker);
        if (!COLLISION_GetFreeCoordinates(pRoom, &tCoord, 1, 0x3C01) && !COLLISION_GetFreeCoordinates(pRoom, &tCoord, 2, 0x3C01) && !COLLISION_GetFreeCoordinates(pRoom, &tCoord, 3, 0x3C01))
        {
            *pContinueAi = 0;
            *pIdle = 1;
            return;
        }
        if (!Teleport(pGame, pUnit, pRoom, tCoord.nX, tCoord.nY, 0, 0))
        {
            *pContinueAi = 0;
            *pIdle = 1;
            return;
        }
        pQuestDataEx->bJerhynTeleportedToPalace = true;
        pQuestDataEx->bJerhynInPalace = true;
        return;
    }
    pQuestDataEx->bGuardAtPost = false;
    pQuestDataEx->bGuardSteppedAside = true;
    sub_000000014042CA70(pGame, pUnit, pQuestDataEx->tHaremBlockerCoords.nX, pQuestDataEx->tHaremBlockerCoords.nY);
    *pIdle = 0;
}
