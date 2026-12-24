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
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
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
    char p2F8[0x10];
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

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState(D2QuestDataStrc* pQuestData, int nState)
{
    char szMessage[128];
    pQuestData->fState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pQuestData->pGame), szMessage);
}
// iblis: differs the same object under the type this unit uses
typedef int (*UnitCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
// iblis: differs the same objects under the type names this unit uses

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, D2UnitStrc* pUnit, UnitCallback pfnCallback)
{
    pQuestData->nState = nState;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pUnit, pfnCallback);
}

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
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
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

struct D2DrlgRoomStrc
{
    char p000[0x50];
    unsigned int dwFlags;                   // 0x050
};
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};
struct D2Act5Quest5Strc
{
    char p000[0x1];
    bool bQualKehkActivated;                // 0x001
    char p002[0xA];
    int nActivePortalCount;                 // 0x00C
    bool bActive;                           // 0x010
    bool bStatuesReset;                      // 0x011
    char p012[0x2];
    int nAncientStatueGUID[3];              // 0x014
    int nAncientMonsterGUID[3];             // 0x020
    bool bAncientMonsterSpawned[4];         // 0x02C
    int nAncientStatueObjectMode[3];        // 0x030
    char p03C[0x4];
    int nAncientsSpawned;                   // 0x040
    int nAncientsAlive;                     // 0x044
};
int sub_0000000140341EB0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140341EB0
int sub_00000001403424D0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403424D0

inline D2ActiveRoomStrc* UNITS_GetRoomInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->pRoom : nullptr;
    }
}

inline void QUESTS_CycleStatus(D2QuestDataStrc* pQuestData, unsigned char nState)
{
    if (pQuestData->nState != nState)
    {
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, nState, nullptr, (UnitCallback)sub_0000000140341EB0);
    }
}

inline bool ACT5Q5_ActivateAncientStatues(D2QuestDataStrc* pQuestData, D2Act5Quest5Strc* pQuestDataEx)
{
    D2UnitStrc* apStatues[3];
    for (int i = 0; i < 3; ++i)
    {
        apStatues[i] = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nAncientStatueGUID[i]);
        if (!apStatues[i])
            return false;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoomInline(apStatues[i]);
        if (pRoom)
            pRoom->data->dwFlags |= 0x400000;
    }
    for (int i = 0; i < 3; ++i)
    {
        UNITS_ChangeAnimMode(apStatues[i], 3);
        EVENT_ScheduleTimer(pQuestData->pGame, apStatues[i], 7, pQuestData->pGame->dwGameFrame + 20, nullptr, 0, 0, 0);
        pQuestDataEx->nAncientStatueObjectMode[i] = 3;
    }
    pQuestDataEx->nAncientsSpawned = 0;
    pQuestDataEx->nAncientsAlive = 0;
    return true;
}

// Reacts to the messages of the act's townspeople and of the altar, which wakes the statues.
// Adapted from Iblis-Codex ACT5Q5_Callback11_ScrollMessage (Source/D2Game/Quests/a5q5.cpp).
// 0x00000001403425F0
void ACT5Q5_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const short nNpc = pQuestArg->nNPCNo;
    const unsigned short nMessage = pQuestArg->nMessageIndex;
    D2Act5Quest5Strc* pQuestDataEx = GetDataEx<D2Act5Quest5Strc>(pQuestData);
    if (nMessage == 20153)
    {
        if (nNpc == 515)
        {
            if (!pQuestData->bNotIntro || pQuestData->fState != 1)
                return;
            QUESTS_SetState(pQuestData, 2);
            QUESTS_CycleStatus(pQuestData, 1);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, (UnitCallback)sub_00000001403424D0);
            pQuestDataEx->bQualKehkActivated = true;
            return;
        }
    }
    else if (nMessage == 20002)
    {
        if (pQuestData->bNotIntro && pQuestData->fState < 4)
            QUESTS_CycleStatus(pQuestData, 3);
        if (pQuestDataEx->nActivePortalCount > 0)
            return;
        for (int i = 0; i < 3; ++i)
        {
            if (pQuestDataEx->nAncientStatueObjectMode[i] != 0)
                return;
        }
        if (ACT5Q5_ActivateAncientStatues(pQuestData, pQuestDataEx))
        {
            pQuestDataEx->bActive = true;
            pQuestDataEx->bStatuesReset = true;
        }
        return;
    }
    else if (nMessage == 20169)
    {
        QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), 39, 4);
        return;
    }
    switch (nNpc)
    {
    case 511:
        if (nMessage == 20167)
            QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 5);
        break;
    case 512:
        if (nMessage == 20166)
            QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 7);
        break;
    case 513:
        if (nMessage == 20168)
            QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 8);
        break;
    case 515:
        if (nMessage == 20164)
            QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 9);
        break;
    case 520:
        if (nMessage == 20165)
            QUESTRECORD_SetQuestState(sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer), pQuestData->nQuest, 6);
        break;
    }
}
