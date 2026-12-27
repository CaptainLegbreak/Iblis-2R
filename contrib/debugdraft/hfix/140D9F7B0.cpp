// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

struct Object_140D9F7B0;
struct Object_140D9F7B0_1;
struct Object_140D9F7B0_2;
struct Quest;
struct Object_140D9F7B0_2
{
    void* p00;                              // 0x00
    Quest* p08;                             // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    Object_140D9F7B0_2* p18;                // 0x18
};
struct Object_140D9F7B0_1
{
    char _unk0x00[0x21D8];
    Object_140D9F7B0* p21E0;                // 0x21D8
};
struct Object_140D9F7B0
{
    char _unk0x00[0x8];
    int bExecuting;                         // 0x08
    char _unk0x0C[0xC];
    Object_140D9F7B0_2* p18;                // 0x18
    int n20;                                // 0x20
};
struct Quest
{
    char _unk0x00[0x8];
    Object_140D9F7B0_1* p08;                // 0x08
};

void* sub_0000000140DA5170(void*);   // 0x0000000140DA5170
void* sub_0000000141A00380();   // 0x0000000141A00380

// 0x0000000140D9F7B0
void QUESTS_CreateTimer(Quest* pArg1, void* pArg2, int nArg3)
{
    Object_140D9F7B0* pQuestHead = pArg1->p08->p21E0;
    if (pQuestHead)
    {
#line 1020 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
        D2_ASSERT(!pQuestHead->bExecuting);
        Object_140D9F7B0_2* pLocal1 = pQuestHead->p18;
        Object_140D9F7B0_2* pLocal2 = (Object_140D9F7B0_2*)sub_0000000140DA5170(sub_0000000141A00380());
        pLocal2->p18 = pLocal1;
        pLocal2->p08 = pArg1;
        pLocal2->p00 = pArg2;
        pLocal2->n10 = pQuestHead->n20 + nArg3;
        pLocal2->n14 = nArg3;
        pQuestHead->p18 = pLocal2;
    }
}
