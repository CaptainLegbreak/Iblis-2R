// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
#include "D2Assert.h"

#define D2_ASSERT_TEXT(expr, text) \
    ((void)((expr) || ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text, true }; \
        return D2_ReportAssert(&site); }() && (__debugbreak(), 0))))

struct Object_140D9DFB0;
struct Object_140D9DFB0_1;
struct Object_140D9DFB0
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};
struct Object_140D9DFB0_1
{
    char _unk0x00[0xC];
    int n0C;                            // 0x0C
    void* p10;                          // 0x10
};

int sub_00000001409A5180(void*, int, int);   // 0x00000001409A5180

// 0x0000000140D9DFB0
int sub_0000000140D9DFB0(Object_140D9DFB0* pArg1, int nArg2, int nArg3)
{
    Object_140D9DFB0_1* pLocal1 = (Object_140D9DFB0_1*)pArg1->p21E0;
#line 2226 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT_TEXT(pLocal1->n0C, "pQuestHead->bPickedSet");
    return sub_00000001409A5180(pLocal1->p10, nArg2, nArg3);
}
