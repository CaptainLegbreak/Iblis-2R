// arguments 5 and 6 of sub_000000014032CE10 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// Source by chat 2r-l5q3 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Quest event: when the quest is past its intro, the target drops a unique item (quality 7) with the 'hfh ' drop
// code, and the quest counts the drop.
#include "D2Assert.h"

struct D2GameStrc;

struct D2UnitStrc
{
    char unk0x00[0x118];
    int dwDropItemCode;                     // 0x118
};

struct D2QuestDataStrc
{
    char unk0x00[0x11];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x30 - 0x12];
    int n30;                                // 0x30
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
};

D2UnitStrc* sub_000000014032CE10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pItemDrop, int nUnused, int nFlags);   // 0x000000014032CE10
// iblis: differs D2MOO's D2GAME_DropItemAtUnit: the third argument is the item quality and the dropped item is returned

// 0x0000000140435FE0
void sub_0000000140435FE0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
        return;

    D2_ASSERT(pQuestArg->pTarget);
    pQuestArg->pTarget->dwDropItemCode = ' hfh';

    int nItemLevel;
    if (sub_000000014032CE10(pQuestArg->pGame, pQuestArg->pTarget, 7, &nItemLevel, nullptr, 0, 0))
        ++pQuestData->n30;
}
