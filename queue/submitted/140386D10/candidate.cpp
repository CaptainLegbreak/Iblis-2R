#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Unit_140386B80;

struct BitBuffer_140386D10
{
    unsigned char* pBuffer;                 // 0x00
};
struct QuestControl_140386D10
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    BitBuffer_140386D10* pQuestFlags;       // 0x10
    char unk0x18[0x2C - 0x18];
    unsigned char nEvent;                   // 0x2C
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    QuestControl_140386D10* pQuestControl;  // 0x21D8
};
struct QuestExtra_140386D10
{
    void* p00;                              // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
};
struct Quest_140386D10
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10;
    unsigned char bNotIntro;                // 0x11
    char unk0x12;
    unsigned char n13;                      // 0x13
    char unk0x14[0x1C - 0x14];
    unsigned char n1C;                      // 0x1C
    char unk0x1D[0x20 - 0x1D];
    QuestExtra_140386D10 tExtra;            // 0x20
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[8];
    D2UnitStrc* pTarget;                    // 0x10
};

typedef int (*UnitCallback_140386D10)(D2GameStrc*, D2UnitStrc*, void*);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, D2UnitStrc* pUnit, UnitCallback_140386D10 pfnCallback);   // 0x0000000140378CE0
// iblis: differs the callback takes the game, the unit and the context, which the established void callback drops
int sub_00000001403869E0(D2GameStrc*, D2UnitStrc*, void*);   // 0x00000001403869E0
int sub_0000000140386B80(D2GameStrc*, Unit_140386B80*);   // 0x0000000140386B80
int sub_0000000140386C10(D2GameStrc*, D2UnitStrc*);   // 0x0000000140386C10
int sub_0000000140386C80(D2GameStrc*, D2UnitStrc*);   // 0x0000000140386C80
int sub_000000014036B560(D2GameStrc*, D2UnitStrc*);   // 0x000000014036B560
int sub_00000001403863E0(D2GameStrc*, D2UnitStrc*);   // 0x00000001403863E0

// Sets one state bit of a quest in the game's own quest flags (QUESTRECORD_SetQuestState, inlined by LTCG).
inline void SetGlobalState_140386D10(D2GameStrc* pGame, int nQuest, int nState)
{
    static const unsigned int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    BitBuffer_140386D10* pQuestFlags = pGame->pQuestControl->pQuestFlags;
    D2_ASSERT(pQuestFlags);
    const long long nBit = (long long)(nQuest * 16) + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= (unsigned char)gnMasks[nBit & 7];
}

// Publishes a quest event, then runs its effect for every player.
inline void TriggerEffect_140386D10(D2GameStrc* pGame, unsigned char nEvent)
{
    pGame->pQuestControl->nEvent = nEvent;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, reinterpret_cast<UnitCallback_140386D10>(sub_000000014036B560));
}

// Quest 35's monster-killed callback: remembers the target's room, runs the per-player callbacks, sets state 13 in the
// game's quest flags, publishes event 15 and moves the quest on to step 3 when it is not there yet.
// 0x0000000140386D10
void sub_0000000140386D10(Quest_140386D10* pQuest, D2QuestArgStrc* pArg)
{
    if (!pQuest->bNotIntro)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pArg->pTarget);
    if (!pRoom)
        return;
    QuestExtra_140386D10* pExtra = &pQuest->tExtra;
    pExtra->pRoom = pRoom;
    SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, sub_00000001403869E0);
    SUNIT_IterateUnitsOfType(pArg->pGame, 0, pArg->pTarget, reinterpret_cast<UnitCallback_140386D10>(sub_0000000140386B80));
    SUNIT_IterateUnitsOfType(pArg->pGame, 0, pArg->pTarget, reinterpret_cast<UnitCallback_140386D10>(sub_0000000140386C10));
    SUNIT_IterateUnitsOfType(pArg->pGame, 0, pArg->pTarget, reinterpret_cast<UnitCallback_140386D10>(sub_0000000140386C80));
    SetGlobalState_140386D10(pQuest->pGame, 35, 13);
    TriggerEffect_140386D10(pQuest->pGame, 15);
    if (pQuest->n13 < 3)
    {
        pQuest->n1C = 0;
        pQuest->n13 = 3;
        SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, reinterpret_cast<UnitCallback_140386D10>(sub_00000001403863E0));
    }
}
