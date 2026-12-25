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

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
struct Quest;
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
int sub_00000001403EEF00(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x00000001403EEF00
int sub_00000001403EEE00(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403EEE00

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
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// 0x00000001403EFBE0
void ACT3Q3_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pQuestData->pGame), "ginbinn acquired");

    D2ItemsTxt* pItemsTxtRecord = ((D2ItemsTxt*)sub_0000000140214DE0(pQuestData->pGame->nItemsTxtVersion, !pQuestArg->pTarget ? -1 : pQuestArg->pTarget->dwClassId));
    if (pQuestData->bNotIntro && pItemsTxtRecord->dwCode == ' 33g')
    {
        QUESTS_UnitIterate(pQuestData, 4, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403EEF00));

        D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pQuestArg->pGame, (Unit_1402C4E80*)pQuestArg->pPlayer));
        D2_ASSERT(pQuestFlags);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 9))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 19, 9);
            SUNIT_AttachSound(pQuestArg->pPlayer, 0x48, pQuestArg->pPlayer);
        }

        QUESTS_SetState_Inline((D2QuestDataStrc*)((Quest*)pQuestData), 4);
        QUESTS_UnitIterate(pQuestData, 3, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403EEF00));
    }

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403EEE00);
}
