// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
#include "D2Assert.h"

#define D2_ASSERT_TEXT(expr, text) \
    ((void)((expr) || ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text, true }; \
        return D2_ReportAssert(&site); }() && (__debugbreak(), 0))))

struct Object_140DA1040;
struct Object_140DA1040_1;
struct Object_140DA1040
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};
struct Object_140DA1040_1
{
    char _unk0x00[0x24];
    unsigned char n24;                  // 0x24
};


// 0x0000000140DA1040
void* QUESTS_GetGlobalSeed(Object_140DA1040* pArg1)
{
    Object_140DA1040_1* pQuestHead = (Object_140DA1040_1*)pArg1->p21E0;
    if (pQuestHead)
    {
        return &pQuestHead->n24;
    }
#line 520 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT_TEXT(pQuestHead, "pQuestHead != nullptr");
    return 0;
}
