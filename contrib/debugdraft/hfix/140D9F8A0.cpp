// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.
#include "D2Assert.h"

struct Object_140D9F8A0;
struct Object_140D9F8A0_1;
struct Object_140D9F8A0_2;
struct Object_140D9F8A0_3;
struct Object_140D9F8A0_3
{
    void* p00;                              // 0x00
    Object_140D9F8A0_1* p08;                // 0x08
    char _unk0x10[0x8];
    Object_140D9F8A0_3* p18;                // 0x18
};
struct Object_140D9F8A0_2
{
    char _unk0x00[0x21D8];
    Object_140D9F8A0* p21E0;                // 0x21D8
};
struct Object_140D9F8A0_1
{
    char _unk0x00[0x8];
    Object_140D9F8A0_2* p08;                // 0x08
};
struct Object_140D9F8A0
{
    char _unk0x00[0x8];
    int bExecuting;                         // 0x08
    char _unk0x0C[0xC];
    Object_140D9F8A0_3* p18;                // 0x18
};

void sub_0000000140D9F9E0(void*, void*, void*, int);   // 0x0000000140D9F9E0
void sub_0000000140DA4F70(void*, void*);   // 0x0000000140DA4F70
void* sub_0000000141A00380();   // 0x0000000141A00380

// 0x0000000140D9F8A0
void sub_0000000140D9F8A0(Object_140D9F8A0_1* pArg1, void* pArg2)
{
    Object_140D9F8A0* pQuestHead = pArg1->p08->p21E0;
    if (pQuestHead)
    {
#line 1041 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
        D2_ASSERT(!pQuestHead->bExecuting);
        Object_140D9F8A0_3* pLocal1 = pQuestHead->p18;
        Object_140D9F8A0_3* pLocal2 = nullptr;
        while (pLocal1)
        {
            if (pLocal1->p00 == pArg2 && pLocal1->p08 == pArg1)
            {
                if (!pLocal2)
                    pQuestHead->p18 = pLocal1->p18;
                else
                    pLocal2->p18 = pLocal1->p18;
                void* pLocal3 = sub_0000000141A00380();
                sub_0000000140DA4F70(pLocal3, pLocal1);
                return;
            }
            pLocal2 = pLocal1;
            pLocal1 = pLocal1->p18;
        }
        sub_0000000140D9F9E0(pArg1->p08, (void*)"Error in timer usage", (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp", 0x427);
    }
}
