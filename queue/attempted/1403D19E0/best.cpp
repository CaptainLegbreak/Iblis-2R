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
    char p107[0x69];
    int dwGameFrame;                        // 0x170
    char p174[0x2064];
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
    char p090[0x22];
    unsigned short nSound;                  // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundTarget;               // 0x0B8
    char p0C0[0x18];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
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
struct D2Act1Quest5Strc
{
    char p000[0x64];
    unsigned short nCountessChestCount;     // 0x064
    char p066[0x26];
    D2QuestGUIDStrc tChestPlayers;          // 0x08C
    D2CoordStrc tCoord;                     // 0x110
    bool bCountessKilled;                   // 0x118
    bool bDeathMissilesCreated;             // 0x119
    bool bTriggerSeqFilter;                 // 0x11A
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    bool bActive;                           // 0x012
    char p013[0x1];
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
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
extern int g_0000000141D70684;   // 0x0000000141D70684
void LogQuest(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014031BB80
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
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
int sub_00000001403D1050(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403D1050
int sub_00000001403D0DB0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403D0DB0
int sub_00000001403D15D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403D15D0
int sub_00000001403D14D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403D14D0
struct D2Act1Quest5Strc;
void sub_00000001403D0B00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403D0B00
bool sub_00000001403D1660(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001403D1660
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, bool (*pfnCallback)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData), int nTicks);   // 0x000000014031B570
void UNITS_GetPosition(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x0000000140237780
void sub_00000001403D16B0(D2QuestDataStrc* pQuestData, D2Act1Quest5Strc* pQuestDataEx);   // 0x00000001403D16B0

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

inline D2Act1Quest5Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act1Quest5Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

__forceinline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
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

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSound, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    pUnit->nSound = nSound;
    pUnit->pSoundTarget = pTarget;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, int nLength)
{
    if (g_0000000141D70684)
        LogQuest(pGame, szMessage, nLength, 4);
}

inline D2BitBufferStrc* UNITS_GetQuestFlags(D2UnitStrc* pUnit, D2GameStrc* pGame)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData->pQuestData[pGame->nDifficulty];
}

inline void ACT1Q5_FinishCountessQuest(D2QuestDataStrc* pQuestData)
{
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403D1050);
    QUESTS_SetGlobalState(pQuestData->pGame, 5, 13);
    if (!GetDataEx(pQuestData)->nCountessChestCount)
        pQuestData->bActive = false;
    else
        pQuestData->pfCallback[10] = sub_00000001403D0B00;
}

inline void ACT1Q5_UpdatePlayerListQuestState(D2GameStrc* pGame, D2QuestGUIDStrc* pList, int nQuest, unsigned short nSound)
{
    for (int i = 0; i < pList->nGUIDCount; ++i)
    {
        D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 0, pList->dwPlayerGUIDs[i]);
        if (pPlayer)
        {
            D2BitBufferStrc* pQuestFlags = UNITS_GetQuestFlags(pPlayer, pGame);
            if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, nQuest, 13);
                QUESTRECORD_SetQuestState(pQuestFlags, nQuest, 0);
                SUNIT_AttachSound(pPlayer, nSound, pPlayer);
            }
        }
    }
}

// ACT1Q5_Callback08_MonsterKilled (1.14d, body from Iblis-Codex): ends the countess's quest when she dies.
// 0x00000001403D19E0
void sub_00000001403D19E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    UNITS_GetPosition(pQuestArg->pTarget, &GetDataEx(pQuestData)->tCoord);
    if (pQuestData->bNotIntro)
    {
        QUESTS_DebugOutput(pQuestData->pGame, "Finished quest", 14);
        pQuestData->pfCallback[2] = nullptr;
        QUESTS_SetState_Inline(pQuestData, 5);
        GetDataEx(pQuestData)->bTriggerSeqFilter = true;
        ACT1Q5_FinishCountessQuest(pQuestData);
        GetDataEx(pQuestData)->bCountessKilled = true;
        pQuestData->pfCallback[8] = nullptr;
        QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->nQuest, 13);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403D0DB0);
        ACT1Q5_UpdatePlayerListQuestState(pQuestArg->pGame, &GetDataEx(pQuestData)->tChestPlayers, pQuestData->nQuest, 44);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403D15D0);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403D14D0);
        QUESTS_CreateTimer(pQuestData, sub_00000001403D1660, 7);
    }
    sub_00000001403D16B0(pQuestData, GetDataEx(pQuestData));
    if (!GetDataEx(pQuestData)->bDeathMissilesCreated)
        Event(pQuestData->pGame, pQuestArg->pTarget, 7, pQuestData->pGame->dwGameFrame + 10, nullptr, 22, 0, 0);
}
