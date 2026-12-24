// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
};

struct D2QuestControlStrc
{
    char unk0x00[0xC];
    int bInitialized;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};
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
struct D2Act3Quest5Strc
{
    int nLastKilledMonsterGUID;             // 0x00
    unsigned char bOrmusActivated;          // 0x04
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    unsigned char nActNo;                   // 0x010
    bool bNotIntro;                         // 0x011
    unsigned char bActive;                  // 0x012
    unsigned char nLastState;               // 0x013
    unsigned char nInitNo;                 // 0x014
    char unk0x15[0x7];
    unsigned char nStatusFlags;             // 0x01C
    char unk0x1D[0x3];
    D2Act3Quest5Strc tQuestDataEx;          // 0x020
    char unk0x28[0x1C0];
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
// iblis: differs the same object under the type this unit uses
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, void (*pfCallback)(), bool bFlag);   // 0x000000014031C510
// iblis: differs the same object under the type this unit uses
void VisitPlayer();   // 0x00000001403F2290
// iblis: differs the same object under the type this unit uses
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
struct D2OptionalBoolStrc
{
    bool bValue;                            // 0x00
    bool bHasValue;                         // 0x01

    D2OptionalBoolStrc() : bHasValue(false) {}
};
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nCode, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs the same object under the type this unit uses
int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x0000000140281330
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

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bInitialized);
    return sub_0000000140281330(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bInitialized);
    if (pGame->pQuestControl->pQuestFlags)
    {
        QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
        return;
    }
    D2_ASSERT(false);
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

// What a player has just heard: Ormus starts the search for the temple; Cain takes the Khalim pieces left over and closes the quest.
// 0x00000001403F2690
void ACT3Q5_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 0) == 1)
        return;
    if (nNPCNo == 255)
    {
        if (nMessageIndex == 594)
        {
            // a local pointer keeps the two calls apart until the branches are laid out
            void (*const pfStateDebug)(D2QuestDataStrc*, int) = QUESTS_StateDebug_Inline;
            if (QUESTS_GetGlobalState(pQuestArg->pGame, 17, 13) == 1)
                pfStateDebug(pQuestData, 2);
            else
                QUESTS_StateDebug_Inline(pQuestData, 3);
            pQuestDataEx->bOrmusActivated = 1;
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
    else if (nNPCNo == 245)
    {
        if (nMessageIndex == 626 && QUESTRECORD_GetQuestState(pQuestFlags, 21, 4))
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
            {
                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' yeq', D2OptionalBoolStrc());
                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' rhq', D2OptionalBoolStrc());
                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' rbq', D2OptionalBoolStrc());
                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' 1fq', D2OptionalBoolStrc());
                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' 2fq', D2OptionalBoolStrc());
            }
            if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 13) && pQuestData->nInitNo != 7)
            {
                QUESTS_SetGlobalState(pQuestArg->pGame, 21, 13);
                pQuestData->nStatusFlags = 0;
                IteratePlayers(pQuestData, 13, 0, VisitPlayer, false);
                QUESTS_StateDebug_Inline(pQuestData, 7);
            }
            pQuestData->pfSeqFilter(pQuestData);
            QUESTRECORD_SetQuestState(pQuestFlags, 21, 0);
            QUESTRECORD_ClearQuestState(pQuestFlags, 21, 4);
            QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer));
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
}
