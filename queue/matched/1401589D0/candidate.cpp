#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C - 0x04];
    int mode;                         // 0x0C
    char unk0x10[0x38 - 0x10];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EC15F4;   // 0x0000000141EC15F4
extern int g_0000000141EC1670;   // 0x0000000141EC1670

D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
// iblis: differs the same unit lookup, returning the unit type it is used as here
int sub_0000000140075CF0(D2UnitStrc* pUnit, int bIdle);   // 0x0000000140075CF0
struct sub_00000001400E7A30_Object;
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);   // 0x00000001400E2A20
void sub_00000001400CD890(D2UnitStrc* pUnit, int nValue);   // 0x00000001400CD890
void sub_0000000140143330(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x0000000140143330
void sub_0000000140147CC0(char nCode);   // 0x0000000140147CC0
struct Object;
void sub_00000001402A9C50(Object* o);   // 0x00000001402A9C50

// The unit's dynamic path; tiles have none.
static __forceinline D2DynamicPathStrc* UNITS_GetDynamicPath_1401589D0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

// Ends the local player's mode 3 (when allowed): clears flag 0x40, puts the player back to mode 2 where it can, sends
// message 0x4A and refreshes the path history.
// 0x00000001401589D0
void sub_00000001401589D0()
{
    g_0000000141EC15F4 = 0;
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer || g_0000000141EC1670 || pPlayer->dwUnitType != 0 || pPlayer->mode != 3)
        return;
    pPlayer->dwFlagEx &= ~0x40u;
    if (sub_0000000140075CF0(pPlayer, 2))
    {
        sub_00000001400E2A20(reinterpret_cast<sub_00000001400E7A30_Object*>(pPlayer));
        sub_00000001400CD890(pPlayer, 2);
        sub_0000000140143330(pPlayer, 2, 0);
    }
    sub_0000000140147CC0(0x4A);
    sub_00000001402A9C50((Object*)UNITS_GetDynamicPath_1401589D0(pPlayer));
}
