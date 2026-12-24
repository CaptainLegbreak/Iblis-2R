#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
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
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    char p090[0x48];
    char p0E0[0xDD];
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    unsigned short nNPCNo;                  // 0x028
    char p02A[0x6];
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
    char p012[0x2];
    char p015[0x3];
    int nTargetQuest;                             // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;           // 0x1E8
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
    QuestGame_14031BB80* pGame;                              // 0x08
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
void sub_000000014031C510(D2QuestDataStrc* pQuestData, int nState, void* pArg, UnitCallback pfnCallback, char nIterate);   // 0x000000014031C510
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
// iblis: differs the same objects under the type names this unit uses
int sub_00000001403D22A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D22A0
int sub_00000001403D21B0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D21B0

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

// 0x0000000141578E10
const unsigned int g_dwInverseBitMasks[32] =
{
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFF7, 0xFFFFFFEF, 0xFFFFFFDF, 0xFFFFFFBF, 0xFFFFFF7F,
    0xFFFFFEFF, 0xFFFFFDFF, 0xFFFFFBFF, 0xFFFFF7FF, 0xFFFFEFFF, 0xFFFFDFFF, 0xFFFFBFFF, 0xFFFF7FFF,
    0xFFFEFFFF, 0xFFFDFFFF, 0xFFFBFFFF, 0xFFF7FFFF, 0xFFEFFFFF, 0xFFDFFFFF, 0xFFBFFFFF, 0xFF7FFFFF,
    0xFEFFFFFF, 0xFDFFFFFF, 0xFBFFFFFF, 0xF7FFFFFF, 0xEFFFFFFF, 0xDFFFFFFF, 0xBFFFFFFF, 0x7FFFFFFF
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

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] &= g_dwInverseBitMasks[nBit & 7];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    // the second argument is never read and the link removed it, so its value here is not known
    sub_00000001403130A0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pQuestFlags);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pList, int nPlayerGUID)
{
    if (pList->nGUIDCount >= 32)
        return;
    for (int i = 0; i < pList->nGUIDCount; ++i)
    {
        if (pList->dwPlayerGUIDs[i] == nPlayerGUID)
            return;
    }
    pList->dwPlayerGUIDs[pList->nGUIDCount] = nPlayerGUID;
    ++pList->nGUIDCount;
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

struct D2Act1Quest6Strc
{
    D2QuestGUIDStrc tGUIDs1;                // 0x00
    D2QuestGUIDStrc tGUIDs2;                // 0x84
    D2QuestGUIDStrc tGUIDs3;                // 0x108
    char p18C[0x9];
    bool bCainActivated;                    // 0x195
};

inline D2Act1Quest6Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act1Quest6Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

// ACT1Q6_Callback11_ScrollMessage (1.14d 0x00595C60, body from Iblis-Codex): what a player has just heard about Andariel. Cain's first message starts
// the quest and Warriv's closes it; the other messages take the player off a speaker's list.
// 0x00000001403D2350
void sub_00000001403D2350(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    const int nUnitId = UNITS_GetUnitId(pQuestArg->pPlayer);
    D2Act1Quest6Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (nNPCNo == 265)
    {
        if (nMessageIndex == 166)
        {
            QUESTS_StateDebug_Inline(pQuestData, 2);
            pQuestDataEx->bCainActivated = true;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403D22A0));
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 184)
            QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tGUIDs1, nUnitId);
    }
    else if (nNPCNo == 155)
    {
        if (nMessageIndex != 183)
            return;
        sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 6, 1))
            return;
        if (QUESTRECORD_GetQuestState(pQuestFlags, 6, 13))
        {
            pQuestData->nStatusFlags = 0;
            sub_000000014031C510(pQuestData, 13, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403D21B0), 0);
            QUESTS_StateDebug_Inline(pQuestData, 5);
            QUESTS_SetGlobalState(pQuestData->pGame, 6, 13);
        }
        QUESTRECORD_ClearQuestState(pQuestFlags, 6, 1);
        QUESTRECORD_SetQuestState(pQuestFlags, 6, 0);
        QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer));
        QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
    }
    else if (nNPCNo == 148)
    {
        if (nMessageIndex == 179)
            QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tGUIDs2, nUnitId);
    }
    else if (nNPCNo == 150)
    {
        if (nMessageIndex == 181)
            QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tGUIDs3, nUnitId);
    }
}
