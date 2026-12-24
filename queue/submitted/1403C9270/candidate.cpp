// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
};

struct D2GameStrc;
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    void* unk0x20;
    unsigned short nNPCNo;                  // 0x28
    char unk0x2A[0x6];
    unsigned short nMessageIndex;           // 0x30
};
struct D2QuestGUIDListStrc
{
    int aPlayerGUIDs[32];                   // 0x00
    unsigned short nCount;                  // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    char unk0x10[0x4];
    unsigned char nInitNo;                  // 0x014
    char unk0x15[0x7];
    unsigned char nStatusFlags;             // 0x01C
    char unk0x1D[0x6];
    bool timerStarted;                  // 0x023
    char unk0x24[0x1C4];
    D2QuestGUIDListStrc players; // 0x1E8
    char unk0x26C[0x84];
    int nQuest;                             // 0x2F0
    char unk0x2F4[0x14];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);   // 0x308
};
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same object under the type this unit uses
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
struct D2Act1Quest2Ex
{
    char unk0x20[0x3];
    bool bKashyaActivated;                            // 0x23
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
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, void (*pfCallback)(), bool bFlag);   // 0x000000014031C510
// iblis: differs the same object under the type this unit uses
void VisitPlayer();   // 0x00000001403C90C0
// iblis: differs the same object under the type this unit uses
void sub_00000001403C9140();   // 0x00000001403C9140
// iblis: differs the same object under the type this unit uses
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, void (*pfCallback)());   // 0x000000014032D5F0
// iblis: differs the same object under the type this unit uses
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
void sub_00000001403130A0(D2ClientStrc* pClient, int nUnused, unsigned char nType, int nArg, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
// iblis: differs the same object under the type this unit uses
void D2GAME_NPC_AssignMercenary(D2GameStrc* pGame, D2UnitStrc* pPlayer, short nVendorId);   // 0x0000000140377780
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
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] &= g_dwInverseBitMasks[nBit & 7];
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
    sub_00000001403130A0(UNITS_GetClient(pPlayer), 0, 6, 0, pQuestFlags);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void QUESTS_AddPlayerGUID(D2QuestGUIDListStrc* pList, int nPlayerGUID)
{
    if (pList->nCount >= 32)
        return;
    for (int i = 0; i < pList->nCount; ++i)
    {
        if (pList->aPlayerGUIDs[i] == nPlayerGUID)
            return;
    }
    pList->aPlayerGUIDs[pList->nCount] = nPlayerGUID;
    ++pList->nCount;
}

// What a player has just heard from Kashya: her first message starts the quest, her last one closes it.
// 0x00000001403C9270
void ACT1Q2_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act1Quest2Ex* pQuestDataEx = reinterpret_cast<D2Act1Quest2Ex*>(reinterpret_cast<char*>(pQuestData) + 0x20);
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    if (nNPCNo != 150)
        return;
    if (nMessageIndex == 81)
    {
        pQuestDataEx->bKashyaActivated = true;
        QUESTS_SetState_Inline(pQuestData, 2);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403C9140);
        sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 92)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1))
            return;
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 13) && pQuestData->nInitNo != 5)
        {
            pQuestData->nStatusFlags = 0;
            IteratePlayers(pQuestData, 13, 0, VisitPlayer, false);
            QUESTS_SetState_Inline(pQuestData, 5);
            pQuestData->pfSeqFilter(pQuestData);
        }
        QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuest, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuest, 1);
        QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
        QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer));
        D2GAME_NPC_AssignMercenary(pQuestData->pGame, pQuestArg->pPlayer, 150);
        sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
}
