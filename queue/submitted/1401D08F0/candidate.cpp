#include "D2Assert.h"

struct Unit_1401D08F0
{
    int dwType;                             // 0x00
    char unk0x04[0x34];
    void* pUnk38;                           // 0x38
};

bool sub_0000000140294F00(Unit_1401D08F0* pUnit);   // 0x0000000140294F00
void sub_00000001401BCEF0(Unit_1401D08F0* pUnit, void* pValue);   // 0x00000001401BCEF0

// When 0x140294F00 accepts the unit (which must exist and not be type 5), passes it and its pointer at 0x38 to
// 0x1401BCEF0 and returns 1; returns 0 otherwise.
// 0x00000001401D08F0
int sub_00000001401D08F0(Unit_1401D08F0* pUnit)
{
    if (sub_0000000140294F00(pUnit))
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->dwType != 5);
        sub_00000001401BCEF0(pUnit, pUnit->pUnk38);
        return 1;
    }
    return 0;
}
