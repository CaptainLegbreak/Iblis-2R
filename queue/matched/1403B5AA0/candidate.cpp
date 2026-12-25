#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct Target_140313930;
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
    int nOwnerId;                       // 0x0F8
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
    int nOldLevel;                          // 0x028
    char p02C[0x4];
    int nNewLevel;                          // 0x030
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
    char p012[0x1];
    unsigned char nState;               // 0x013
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
    D2QuestDataStrc* pNext;                 // 0x310
};
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p000[0x50];
    unsigned int dwFlags;                   // 0x050
    char p054[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x000
    char p008[0x10];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x018
    char p020[0x20];
    int nNumRooms;                          // 0x040
    char p044[0x64];
    D2UnitStrc* pUnitFirst;                 // 0x0A8
};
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
void sub_0000000140354090(D2UnitStrc* pUnit, bool bValue);   // 0x0000000140354090
void sub_00000001402C4210(Target_140313930*,D2UnitStrc* pUnit);   // 0x00000001402C4210
void sub_00000001402F48B0(D2GameStrc* pGame, UnitCallback pfnCallback, D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F48B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
struct D2ClientStrc
{
    char p000[0x278];
    D2UnitStrc* pPlayer;                    // 0x278
};
int sub_00000001403B4F00(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x00000001403B4F00
int sub_00000001403B4F80(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x00000001403B4F80
void ACT2Q4_InitializeJerhynMonster(D2QuestDataStrc* pQuestData, D2ActiveRoomStrc* pFreeRoom, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord);   // 0x00000001403B5790
void sub_000000014031FB10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014031FB10
// iblis: differs the same objects under the type names this unit uses

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

struct UnitLists_14032BC10
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    UnitLists_14032BC10* pLists = reinterpret_cast<UnitLists_14032BC10*>(pGame);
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, void* pArg, UnitCallback pfnCallback, bool bIterate)
{
    pQuestData->nState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pArg, pfnCallback);
}

__forceinline unsigned long long MONSTERAI_CountInteractUnits(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* p = pNear->pUnitFirst; p; p = p->pRoomNext)
        {
            if (p->dwUnitType == 0)
            {
                D2PlayerDataStrc* pData = p->pPlayerData;
                if (pData->pClient && pData->pClient->pPlayer == p)
                {
                    int nId = -1;
                    if (pUnit)
                        nId = pUnit->id;
                    if (pData->nOwnerId == nId)
                        ++nCount;
                }
            }
        }
    }
    return nCount;
}

inline bool MONSTERAI_HasInteractUnit(D2UnitStrc* pUnit)
{
    const unsigned long long nCount = MONSTERAI_CountInteractUnits(pUnit);
    sub_0000000140354090(pUnit, true);
    return nCount != 0;
}

void GAME_RemoveUnit(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x00000001402C4330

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
            pCoord->nX = pPath->wPosX;
            pCoord->nY = pPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}



// ACT2Q4_Callback03_ChangedLevel (1.14d, body from Iblis-Codex).
// 0x00000001403B5AA0
void sub_00000001403B5AA0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act2Quest4Strc* pQuestDataEx = GetDataEx(pQuestData);
    const int nOldLevel = pQuestArg->nOldLevel;
    const int nNewLevel = pQuestArg->nNewLevel;
    if (nNewLevel == 74)
    {
        bool bChanged = false;
        if (pQuestData->fState < 4)
        {
            bChanged = true;
            QUESTS_SetState_Inline(pQuestData, 4);
        }
        if (pQuestData->nState < 4)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 4, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403B4F00), true);
        }
        else if (!bChanged)
            return;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403B4F80));
        return;
    }
    if (nNewLevel == 50)
    {
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), 12, 8);
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), 12, 7);
    }
    if (nOldLevel != 40)
        return;
    if (pQuestDataEx->bJerhynStartInitialized == 1)
    {
        D2UnitStrc* pUnit = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nJerhynGUID);
        if (pUnit)
        {
            if (MONSTERAI_HasInteractUnit(pUnit))
                return;
            GAME_RemoveUnit(pUnit, pQuestData->pGame);
        }
        pQuestDataEx->bJerhynStartInitialized = false;
    }
    if (!pQuestDataEx->bJerhynPalaceInitialized && pQuestDataEx->bHaremBlockerInitialized)
    {
        D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nHaremBlockerGUID);
        if (pObject)
        {
            D2CoordStrc tCoords;
            UNITS_GetCoords(pObject, &tCoords);
            // the second argument is never read and the link removed it, so its value here is not known
            ACT2Q4_InitializeJerhynMonster(pQuestData, nullptr, UNITS_GetRoom(pObject), &tCoords);
        }
    }
    sub_000000014031FB10(pQuestData, pQuestArg);
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) == 1)
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 1) == 1)
        return;
    if (pQuestData->fState == 3)
    {
        QUESTS_SetState_Inline(pQuestData, 4);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403B4F80));
    }
}
