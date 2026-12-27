// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
#include "D2Assert.h"

#define D2_ASSERT_TEXT(expr, text) \
    ((void)((expr) || ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text, true }; \
        return D2_ReportAssert(&site); }() && (__debugbreak(), 0))))

struct D2ClientStrc;
struct Object_140D9CCB0;
struct Object_140D9CCB0_1;
struct Object_140D9CCB0_2;
struct Object_140D9CCB0
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};
struct Object_140D9CCB0_1
{
    char _unk0x00[0xC];
    int n0C;                            // 0x0C
    void* p10;                          // 0x10
};
struct Object_140D9CCB0_2
{
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    char _unk0x02[0x6E];
};

void* sub_00000001409A55B0(void**, void*, unsigned short, int);   // 0x00000001409A55B0
void sub_0000000140C78DF0(D2ClientStrc*, void*);   // 0x0000000140C78DF0

// 0x0000000140D9CCB0
void sub_0000000140D9CCB0(Object_140D9CCB0* pArg1, void* pArg2)
{
    Object_140D9CCB0_1* pLocal1 = (Object_140D9CCB0_1*)pArg1->p21E0;
#line 2150 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT_TEXT(pLocal1->n0C, "pQuestHead->bPickedSet");
    Object_140D9CCB0_2 tLocal2;
    tLocal2.n00 = 41;
    sub_00000001409A55B0((void**)pLocal1->p10, &tLocal2.n01, 96, 0);
    sub_0000000140C78DF0((D2ClientStrc*)pArg2, &tLocal2);
}
