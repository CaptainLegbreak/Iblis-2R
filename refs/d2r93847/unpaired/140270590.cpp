// ProcessOnlineBVT.cpp: asserts that the local player unit exists and is an Amazon (class 0); then, when the
// client flag at +0x11F8 is set, signals "game_ready" (0x1402719C0).
#include "D2Assert.h"

struct D2UnitStrc;

struct D2ClientGlobalsStrc
{
    char _unk0x0000[0x11F8];
    bool bFlag11F8;                                  // +0x11F8
};

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_00000001402719C0(const char* szEvent);   // 0x00000001402719C0

// 0x0000000140270590
void sub_0000000140270590(void* pTest)
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
#line 147 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
    D2_ASSERT(pPlayer);
#line 148 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
    D2_ASSERT(UNITS_GetUnitClassId(pPlayer, __FILE__, __LINE__) == 0);
    if (sub_0000000140076010_GetClientGlobals()->bFlag11F8)
    {
        sub_00000001402719C0("game_ready");
    }
}
