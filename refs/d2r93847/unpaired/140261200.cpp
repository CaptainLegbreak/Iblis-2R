// ProcessAbilitiesBVT.cpp: asserts that the panels with ids 2 and 4 (0x140846190 looks a widget up by id) exist
// and are visible.
#include "D2Assert.h"

struct D2WidgetStrc
{
    char _unk0x00[0x51];
    bool bVisible;                                   // +0x51
};

D2WidgetStrc* sub_0000000140846190(int nId);   // 0x0000000140846190
// iblis: differs the lookup returns the widget (tested as a pointer, +0x51 read); 0x14027D360 declares it int

// 0x0000000140261200
void sub_0000000140261200(void* pTest)
{
#line 240 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(sub_0000000140846190(2) && sub_0000000140846190(2)->bVisible);
#line 241 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(sub_0000000140846190(4) && sub_0000000140846190(4)->bVisible);
}
