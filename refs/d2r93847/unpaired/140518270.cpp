// Quests.cpp: the address of the block at +0x24 of the game's quest control (+0x21D8), asserting it exists.
// Written from the disassembly.
#include "D2Assert.h"

struct D2QuestControlStrc
{
    char _unk0x00[0x24];
    unsigned char aBlock24[0x4];                     // +0x24
};

struct D2GameStrc
{
    char _unk0x0000[0x21D8];
    D2QuestControlStrc* pQuestControl;               // +0x21D8
};

// 0x0000000140518270
void* sub_0000000140518270(D2GameStrc* pGame)
{
    D2QuestControlStrc* pQuestControl = pGame->pQuestControl;
    if (pQuestControl)
        return pQuestControl->aBlock24;
#line 520 "D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(pQuestControl);
    return nullptr;
}
