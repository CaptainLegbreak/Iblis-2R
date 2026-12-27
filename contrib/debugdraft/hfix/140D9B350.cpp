// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
#include "D2Assert.h"

#define D2_ASSERT_TEXT(expr, text) \
    ((void)((expr) || ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text, true }; \
        return D2_ReportAssert(&site); }() && (__debugbreak(), 0))))

struct Object_140D9B350;
struct Object_140D9B350_1;
struct Object_140D9B350
{
    char _unk0x00[0xC];
    int n0C;                            // 0x0C
};
struct Object_140D9B350_1
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};


// 0x0000000140D9B350
int sub_0000000140D9B350(void* pArg1)
{
    Object_140D9B350_1* ptGame = (Object_140D9B350_1*)pArg1;
#line 2094 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT_TEXT(ptGame, "ptGame != nullptr");
    Object_140D9B350* pLocal1 = (Object_140D9B350*)ptGame->p21E0;
    if (!pLocal1)
    {
        return 0;
    }
    return pLocal1->n0C;
}
