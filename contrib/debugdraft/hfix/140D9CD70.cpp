// iblis: std:c++17
// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include <cstring>
#include "D2Assert.h"

typedef bool (*Fn_140D9CD70)(void*, void*, void*, void*, void*);
struct Object_140D9CD70;
struct Object_140D9CD70_1;
struct Object_140D9CD70_2;
struct Object_140D9CD70_3;
struct Object_140D9CD70_4;
struct Object_140D9CD70_4
{
    int Id;                                 // 0x00
    char _unk0x04[0xF];
    unsigned char n13;                      // 0x13
    char _unk0x14[0x2DC];
    int n2F0;                               // 0x2F0
    char _unk0x2F4[0x4];
    Fn_140D9CD70 p2F8;                      // 0x2F8
    char _unk0x300[0x10];
    Object_140D9CD70_4* p310;               // 0x310
};
struct Object_140D9CD70_3
{
    Object_140D9CD70_4* p00;                // 0x00
    char _unk0x08[0x8];
    void* p10;                              // 0x10
};
struct Object_140D9CD70_2
{
    char _unk0x00[0x21D8];
    Object_140D9CD70_3* hsQuestList;        // 0x21D8
};
struct Object_140D9CD70_1
{
    char _unk0x00[0x1];
};
#pragma pack(push, 1)
struct Object_140D9CD70
{
    unsigned char n00;                      // 0x00
    unsigned char an01[1];                  // 0x01
    short _unk0x02;
    int _unk0x04;
    void* _unk0x08[4];
    short _unk0x28;
};
#pragma pack(pop)

void* sub_0000000140BC9360(void*, void*);   // 0x0000000140BC9360
void sub_0000000140DA1D20(void*, void*, void*);   // 0x0000000140DA1D20

// 0x0000000140D9CD70
void* sub_0000000140D9CD70(Object_140D9CD70* pArg1, Object_140D9CD70_2* game, void* pArg3)
{
    Object_140D9CD70 tLocal1;
    tLocal1.n00 = 82;
    Object_140D9CD70_1 tLocal2;
    memset(&tLocal1.an01, 0, 41);
#line 1142 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(game->hsQuestList);
    void* pLocal3 = sub_0000000140BC9360(game, pArg3);
    for (Object_140D9CD70_4* pQuest = game->hsQuestList->p00; pQuest; pQuest = pQuest->p310)
    {
#line 1147 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
        D2_ASSERT(pQuest->Id < (41) && pQuest->Id >= 0);
        if (!pQuest->n13)
            continue;
        else if (!pQuest->p2F8)
            sub_0000000140DA1D20(pQuest, &tLocal1.an01[pQuest->n2F0], pLocal3);
        else
        {
            unsigned char nLocal4 = 0;
            if (pQuest->p2F8(pQuest, pArg3, game->hsQuestList->p10, pLocal3, &nLocal4))
                tLocal1.an01[pQuest->n2F0] = nLocal4;
        }
    }
    *pArg1 = tLocal1;
    return pArg1;
}
