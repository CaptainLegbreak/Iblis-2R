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
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    unsigned char nActNo;                   // 0x010
    bool bNotIntro;                         // 0x011
    unsigned char bActive;                  // 0x012
    unsigned char nState;               // 0x013
    unsigned char nState_14;                   // 0x014
    char unk0x15[0x7];
    unsigned char nStatusFlags;             // 0x01C
    char unk0x1D[0x1CB];
    D2QuestGUIDListStrc players; // 0x1E8
    char unk0x26C[0x84];
    int nQuest;                             // 0x2F0
    char unk0x2F4[0x14];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);   // 0x308
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same object under the type this unit uses
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, void (*pfCallback)(), bool bFlag);   // 0x0000000140367870
// iblis: differs the same object under the type this unit uses
void VisitPlayer();   // 0x000000014040BCD0
// iblis: differs the same object under the type this unit uses
void sub_000000014040C860();   // 0x000000014040C860
// iblis: differs the same object under the type this unit uses
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, void (*pfCallback)());   // 0x0000000140378CE0
// iblis: differs the same object under the type this unit uses
void sub_000000014036B620(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014036B620
// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

// 0x000000014165AC60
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

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bInitialized);
    D2_ASSERT(pGame->pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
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

// What a player has just heard: Drognan's message starts the search for the altar, the scroll read in town ends the quest.
// 0x000000014040BD50
void ACT2Q3_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    switch (pQuestArg->nMessageIndex)
    {
    case 348:
        if (pQuestData->bNotIntro && pQuestArg->nNPCNo == 177)
        {
            if (pQuestData->nState == 1)
            {
                pQuestData->nStatusFlags = 0;
                pQuestData->nState = 2;
            }
            if (pQuestData->nState_14 == 1)
            {
                QUESTS_StateDebug(pQuestData, 2);
                SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040C860);
            }
        }
        break;
    case 362:
    case 363:
    case 364:
    case 365:
    case 366:
    case 367:
    case 368:
    case 369:
    case 370:
    case 371:
    case 372:
    {
        D2GameStrc* pGame = pQuestArg->pGame;
        D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pQuestArg->pPlayer);
        if (pQuestData->nState_14 != 5 && pQuestData->bNotIntro == true && QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 13) != 0)
        {
            pQuestData->nStatusFlags = 0;
            IteratePlayers(pQuestData, 13, 0, VisitPlayer, false);
            QUESTS_StateDebug(pQuestData, 5);
            pQuestData->pfSeqFilter(pQuestData);
        }
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 11, 0);
            QUESTRECORD_ClearQuestState(pQuestFlags, 11, 1);
            QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer));
            if (!pQuestData->bNotIntro)
                QUESTS_SetGlobalState(pQuestData->pGame, 11, 13);
        }
        break;
    }
    }
}
