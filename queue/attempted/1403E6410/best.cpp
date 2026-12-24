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
void LogQuest(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014031BB80
extern int questDebug;   // 0x0000000141D70684
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x000000014031BB80
// iblis: differs this unit's own view of the types; same registers and sizes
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
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pQuestData, pQuestArg]() mutable
    {
        auto& pQuestData2 = pQuestData;
        auto& pQuestArg2 = pQuestArg;
        if (questDebug)
            LogQuest(pQuestData2->pGame, "Finished quest", 14, 4);
        pQuestData2->pfCallback = nullptr;
        QUESTS_StateDebug(pQuestData2, 4);
        pQuestData2->p2B0 = nullptr;
        pQuestData2->pTarget = pQuestArg2->pTarget;
        if (pQuestData2->bNotIntro)
        {
            if (pQuestArg2->pPlayer)
            {
                D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg2->pGame, pQuestArg2->pPlayer);
                D2_ASSERT(pQuestFlags);
                if (!QUESTRECORD_GetQuestState(pQuestFlags, 25, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 25, 1))
                {
                    QUESTRECORD_SetQuestState(pQuestFlags, 25, 13);
                    QUESTRECORD_SetQuestState(pQuestFlags, 25, 1);
                    sub_0000000140281390(pQuestFlags, pQuestData2->nQuest);
                }
            }
            pQuestData2->b30 = 1;
            UNITS_GetPosition(pQuestArg2->pTarget, &pQuestData2->tCoords);
            SUNIT_IterateUnitsOfType(pQuestArg2->pGame, 0, pQuestArg2->pTarget, sub_00000001403E62B0);
            SUNIT_IterateUnitsOfType(pQuestArg2->pGame, 0, pQuestArg2->pTarget, sub_00000001403E6070);
            SUNIT_IterateUnitsOfType(pQuestArg2->pGame, 0, pQuestArg2->pTarget, sub_00000001403E5ED0);
        }
        if (!pQuestData2->b2D)
        {
            pQuestData2->b2D = 1;
            QUESTS_CreateTimer(pQuestData2, sub_00000001403E6100, 3);
        }
    }();
}
