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

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DD231C;   // 0x0000000141DD231C
extern int g_0000000141DD2398;   // 0x0000000141DD2398

D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the same unit lookup, returning the unit type it is used as here
int sub_000000014006C1A0(D2UnitStrc* pUnit, int bIdle);   // 0x000000014006C1A0
struct sub_00000001400D03A0_Object;
void sub_00000001400CB3B0(sub_00000001400D03A0_Object* pObject);   // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc* pUnit, int nValue);   // 0x00000001400B6300
void sub_000000014011DF10(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
void sub_0000000140120D50(char nCode);   // 0x0000000140120D50
struct Object;
void sub_0000000140261EE0(Object* o);   // 0x0000000140261EE0

// The unit's dynamic path; tiles have none.
static __forceinline D2DynamicPathStrc* UNITS_GetDynamicPath_14012D9C0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

// Ends the local player's mode 3 (when allowed): clears flag 0x40, puts the player back to mode 2 where it can, sends
// message 0x4A and refreshes the path history.
// 0x000000014012D9C0
void sub_000000014012D9C0()
{
    g_0000000141DD231C = 0;
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || g_0000000141DD2398 || pPlayer->dwUnitType != 0 || pPlayer->mode != 3)
        return;
    pPlayer->dwFlagEx &= ~0x40u;
    if (sub_000000014006C1A0(pPlayer, 2))
    {
        sub_00000001400CB3B0(reinterpret_cast<sub_00000001400D03A0_Object*>(pPlayer));
        sub_00000001400B6300(pPlayer, 2);
        sub_000000014011DF10(pPlayer, 2, 0);
    }
    sub_0000000140120D50(0x4A);
    sub_0000000140261EE0((Object*)UNITS_GetDynamicPath_14012D9C0(pPlayer));
}
