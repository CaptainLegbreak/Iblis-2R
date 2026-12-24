#include "D2Assert.h"

struct Unit_14018E4A0
{
    int dwType;                             // 0x00
    char unk0x04[0x34];
    void* pUnk38;                           // 0x38
};

bool sub_000000014024DF40(Unit_14018E4A0* pUnit);   // 0x000000014024DF40
void sub_0000000140185B70(Unit_14018E4A0* pUnit, void* pValue);   // 0x0000000140185B70

// When 0x14024DF40 accepts the unit (which must exist and not be type 5), passes it and its pointer at 0x38 to
// 0x140185B70 and returns 1; returns 0 otherwise.
// 0x000000014018E4A0
int sub_000000014018E4A0(Unit_14018E4A0* pUnit)
{
    if (sub_000000014024DF40(pUnit))
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->dwType != 5);
        sub_0000000140185B70(pUnit, pUnit->pUnk38);
        return 1;
    }
    return 0;
}
