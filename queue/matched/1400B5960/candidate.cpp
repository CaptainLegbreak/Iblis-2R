// 0x00000001400B5960
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x124 - 0x04];
    unsigned int dwFlagEx;                  // 0x124
};

struct EventArgs_1400B5960
{
    int nEnable;        // 0x00
    int nUnused04;      // 0x04
    int nValue;         // 0x08
};

int sub_00000001400D8320(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D8320
// iblis: differs this unit tail-calls it and returns its result, so it must return int here
void sub_00000001400BA4F0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
void sub_00000001400CF410(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400CF410
int sub_000000014006C1A0(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0

// Hands a unit event to the handler for the unit's type; for type 4 event 2 also sets or clears extended flag 2.
// 0x00000001400B5960
int sub_00000001400B5960(int nEvent, D2UnitStrc* pUnit, EventArgs_1400B5960* pArgs, int nValue, int nAltValue)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 0:
        return sub_00000001400D8320(nEvent, pUnit, pArgs, nValue);
    case 1:
        sub_00000001400BA4F0(nEvent, pUnit, pArgs, nAltValue);
        break;
    case 2:
        sub_00000001400CF410(nEvent, pUnit, pArgs, nValue);
        return 1;
    case 4:
    {
        int nEnable = pArgs->nEnable;
        if (nEvent == 2)
        {
            sub_000000014006C1A0(pUnit, pArgs->nValue);
            if (nEnable)
                pUnit->dwFlagEx |= 2;
            else
                pUnit->dwFlagEx &= ~2u;
        }
        return 1;
    }
    }
    return 1;
}
