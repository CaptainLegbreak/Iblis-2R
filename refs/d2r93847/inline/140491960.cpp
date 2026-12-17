// 0x0000000140491960  SUNIT_AttachSound (D2MOO SUnit.cpp): sets the unit's event sound and its target, then flags
// the unit for the update (D2R moves the refresh and the flag into 0x14034EB30).
// iblis: std:c++17
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x00[0xB2];
    unsigned short nUpdateType;                      // +0xB2
    char _unk0xB4[0x4];
    D2UnitStrc* pUpdateUnit;                         // +0xB8
};

void sub_000000014034EB30(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EB30

// 0x0000000140491960
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget)
{
#line 1257 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pUnit);

    pUnit->nUpdateType = nSoundId;
    pUnit->pUpdateUnit = pTarget;
    sub_000000014034EB30(pUnit, 1);
}
