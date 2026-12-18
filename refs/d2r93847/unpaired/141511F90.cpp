// LootFilterRuleViewModel.cpp: forwards the held rule (+0x00) to 0x1401C0FA0, asserting it exists. Written from the
// disassembly.
#include "D2Assert.h"

void sub_00000001401C0FA0(void* pRule);   // 0x00000001401C0FA0

struct sub_0000000141511F90_Object
{
    void* pRule;                                     // +0x00
};

// 0x0000000141511F90
void sub_0000000141511F90(sub_0000000141511F90_Object* pObject)
{
    void* pRule = pObject->pRule;
#line 323 "D2Client\\src\\UI\\Widgets\\LootFilterRuleViewModel.cpp"
    D2_VERIFY(pRule);

    sub_00000001401C0FA0(pRule);
}
