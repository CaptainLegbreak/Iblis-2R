// ProcessGameLoadBVT.cpp: asserts that the dismissable modal is shown and that there is no local player unit yet.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2WidgetStrc
{
    char _unk0x00[0x51];
    bool bVisible;                                   // +0x51
};

D2WidgetStrc* sub_0000000140846170(const char* szName);   // 0x0000000140846170
// iblis: differs the widget lookup by name returns the widget pointer (tested as 64-bit, +0x51 read); its verified body says int(void*)
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480

// 0x0000000140250A60
void sub_0000000140250A60(void* pTest)
{
    D2WidgetStrc* pModal = sub_0000000140846170("DismissableModal");
#line 81 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
    D2_ASSERT(pModal && pModal->bVisible);
#line 82 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
    D2_ASSERT(!sub_000000014009A480(sub_000000014008B2D0()));
}
