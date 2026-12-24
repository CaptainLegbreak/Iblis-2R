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
    char p105[0x1];
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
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
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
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
struct D2Act1Quest4Strc
{
    char p000[0x50];
    bool bCompleted;                        // 0x050
    bool bCainInTownSpawned;                // 0x051
    bool bCainInTownSpawnPending;           // 0x052
    char p053[0x5];
    int nInifussTreeObjectMode;             // 0x058
    char p05C[0x14];
    int nCainObjectGUID;                    // 0x070
    bool bCainObjectInitialized;            // 0x074
    char p075[0x4B];
    D2QuestGUIDStrc tQuestGUIDs;            // 0x0C0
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
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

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
int sub_00000001403CB810(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x00000001403CB810
int sub_00000001403CB890(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403CB890
int sub_00000001403CC990(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403CC990
void sub_00000001403CC540(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403CC540
// iblis: differs the same objects under the type names this unit uses
void sub_00000001403CC840(D2QuestDataStrc* pQuestData);   // 0x00000001403CC840
// iblis: differs the same objects under the type names this unit uses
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

inline D2Act1Quest4Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act1Quest4Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const unsigned char* pBuffer = pQuestFlags->pBuffer;
    const int nBit = 16 * nQuest + nState;
    return (pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

__forceinline void QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pList, int nPlayerGUID)
{
    for (int i = 0; i < pList->nGUIDCount; ++i)
    {
        if (pList->dwPlayerGUIDs[i] == nPlayerGUID)
        {
            if (i != pList->nGUIDCount - 1)
                pList->dwPlayerGUIDs[i] = pList->dwPlayerGUIDs[pList->nGUIDCount - 1];
            --pList->nGUIDCount;
            return;
        }
    }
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

inline void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, int nLength)
{
    
        QUESTS_StateDebug(pGame, szMessage);
}

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, void* pArg, UnitCallback pfnCallback, bool bIterate)
{
    pQuestData->nState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pArg, pfnCallback);
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}

// ACT1Q4_Callback03_ChangedLevel (1.14d, body from Iblis-Codex).
// 0x00000001403CCED0
void sub_00000001403CCED0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act1Quest4Strc* pQuestDataEx = GetDataEx(pQuestData);
    const int nOldLevel = pQuestArg->nOldLevel;
    const int nNewLevel = pQuestArg->nNewLevel;
    if (nNewLevel == 38 && !pQuestDataEx->bCainInTownSpawned && !pQuestDataEx->bCompleted && pQuestData->fState >= 6)
    {
        QUESTS_DebugOutput(pQuestData->pGame, "Started quest", 13);
        QUESTS_StateDebug_Inline(pQuestData, 5);
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 4, pQuestArg->pPlayer, reinterpret_cast<UnitCallback>(sub_00000001403CB810), false);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403CB890);
    }
    if (nOldLevel == 1)
    {
        sub_000000014031FB10(pQuestData, pQuestArg);
        QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tQuestGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1) == 1)
            return;
        if (pQuestData->fState == 2)
            QUESTS_StateDebug_Inline(pQuestData, 3);
    }
    if (nNewLevel == 1)
    {
        if (pQuestDataEx->bCainObjectInitialized)
        {
            D2UnitStrc* pCain = SUNIT_GetServerUnit(pQuestArg->pGame, 2, pQuestDataEx->nCainObjectGUID);
            if (pCain && pQuestDataEx->bCainInTownSpawnPending == 1 && !pQuestDataEx->bCainInTownSpawned)

            {
                const int nY = CLIENTS_GetUnitY(pCain);
                const int nX = CLIENTS_GetUnitX(pCain);
                D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pCain);
                sub_00000001403CC540(pQuestArg->pGame, pRoom, nX, nY);
            }
        }
    }
    else if (nNewLevel == 40)
    {
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1) == 1)
            return;
        if (!pQuestDataEx->bCompleted && pQuestData->fState < 6)
        {
            QUESTS_DebugOutput(pQuestData->pGame, "Started quest", 13);
            sub_00000001403CC840(pQuestData);
            QUESTS_StateDebug_Inline(pQuestData, 7);
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 5, pQuestArg->pPlayer, reinterpret_cast<UnitCallback>(sub_00000001403CB810), true);
            QUESTS_SetGlobalState(pQuestData->pGame, 4, 13);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403CC990);
            pQuestDataEx->nInifussTreeObjectMode = 1;
        }
    }
}
