#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x24 - 0x12];
    D2CoordStrc tCoords;                    // 0x24
    char unk0x2C[0x2D - 0x2C];
    bool b2D;                         // 0x2D
    char unk0x2E[0x30 - 0x2E];
    bool b30;                               // 0x30
    char unk0x31[0x38 - 0x31];
    D2UnitStrc* pTarget;                    // 0x38
    char unk0x40[0x280 - 0x40];
    void* pfCallback;                             // 0x280
    char unk0x288[0x2B0 - 0x288];
    void* p2B0;                             // 0x2B0
    char unk0x2B8[0x2F0 - 0x2B8];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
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
struct D2Act4Quest1Ex { char unk0x20[0xD]; bool b2D; char unk0x2E[2]; bool b30; char unk0x31[7]; D2UnitStrc* pTarget; };
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void sub_0000000140281390(D2BitBufferStrc* pQuestFlags, int nQuest);   // 0x0000000140281390
void UNITS_GetPosition(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x0000000140237780
// iblis: differs this unit's own view of the types; same registers and sizes
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs this unit's own view of the types; same registers and sizes
void QUESTS_CreateTimer(D2QuestDataStrc*, bool (*)(D2GameStrc*, D2QuestDataStrc*), int); // 0x14031B570
int sub_00000001403E62B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403E62B0
int sub_00000001403E6070(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403E6070
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_00000001403E5ED0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403E5ED0
// iblis: differs this unit's own view of the types; same registers and sizes
bool sub_00000001403E6100(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001403E6100

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7];
}

// Quest finished: logs it, moves to state 4 and keeps the target. Past the intro, marks quest 25 states 13 and 1 for
// the player (unless done or already at 1), saves the target's position, runs three callbacks over every player, and
// starts the quest's timer once.
// 0x00000001403E6410
void sub_00000001403E6410(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest1Ex* pEx = reinterpret_cast<D2Act4Quest1Ex*>(reinterpret_cast<char*>(pQuestData) + 0x20);
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pQuestData->pGame), "Finished quest");
        pQuestData->pfCallback = nullptr;
        QUESTS_SetState_Inline(pQuestData, 4);
        pQuestData->p2B0 = nullptr;
        pEx->pTarget = pQuestArg->pTarget;
        if (pQuestData->bNotIntro)
        {
            if (pQuestArg->pPlayer)
            {
                D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
                D2_ASSERT(pQuestFlags);
                if (!QUESTRECORD_GetQuestState(pQuestFlags, 25, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 25, 1))
                {
                    QUESTRECORD_SetQuestState(pQuestFlags, 25, 13);
                    QUESTRECORD_SetQuestState(pQuestFlags, 25, 1);
                    sub_0000000140281390(pQuestFlags, pQuestData->nQuest);
                }
            }
            pEx->b30 = 1;
            UNITS_GetPosition(pQuestArg->pTarget, &pQuestData->tCoords);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403E62B0);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403E6070);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403E5ED0);
        }
        if (!pEx->b2D)
        {
            pEx->b2D = 1;
            QUESTS_CreateTimer(pQuestData, sub_00000001403E6100, 3);
        }
}
