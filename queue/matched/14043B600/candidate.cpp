// ACT3Q3_Callback04_ItemPickedUp (a3q3.cpp). Shape from Iblis-Codex's 1.14d body (0x005B9520, credit Codex). In D2R
// QUESTS_DebugOutput, QUESTS_UnitIterate, the QUESTRECORD bit helpers and SUNIT_AttachSound are inlined across files
// (LTCG), so they are defined inline here.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc
{
    char unk0x00[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0xB2 - 0x08];
    uint16_t nSoundId;                      // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                 // 0xB8
    char unk0xC0[0x124 - 0xC0];
    uint32_t dwFlagEx;                      // 0x124
};

struct D2ItemsTxt
{
    char unk0x00[0x80];
    uint32_t dwCode;                        // 0x80
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                         // 0x13
    char unk0x14[0x1C - 0x14];
    uint8_t nStatusFlags;                   // 0x1C
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void LogQuest(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
struct Quest;
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
int sub_000000014043A9B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014043A9B0
int sub_000000014043A8B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014043A8B0
extern int questDebug;   // 0x0000000141D70684

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, uint8_t nState, SUNIT_IterateCallback pfCallback)
{
    pQuestData->nStatusFlags = 0;
    pQuestData->nState = nState;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, pfCallback);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSound, D2UnitStrc* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// 0x000000014043B600
void ACT3Q3_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (questDebug)
        LogQuest(pQuestData->pGame, "ginbinn acquired", 16, 4);

    D2ItemsTxt* pItemsTxtRecord = ((D2ItemsTxt*)sub_000000014025BCE0(pQuestData->pGame->nItemsTxtVersion, !pQuestArg->pTarget ? -1 : pQuestArg->pTarget->dwClassId));
    if (pQuestData->bNotIntro && pItemsTxtRecord->dwCode == ' 33g')
    {
        QUESTS_UnitIterate(pQuestData, 4, sub_000000014043A9B0);

        D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer));
        D2_ASSERT(pQuestFlags);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 9))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 19, 9);
            SUNIT_AttachSound(pQuestArg->pPlayer, 0x48, pQuestArg->pPlayer);
        }

        QUESTS_StateDebug((D2QuestDataStrc*)((Quest*)pQuestData), 4);
        QUESTS_UnitIterate(pQuestData, 3, sub_000000014043A9B0);
    }

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014043A8B0);
}
