// 0x000000014018AED0  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether the target is within melee reach plus a margin: the distance
// (0x140325140) against the melee range 0x140348650 reports through its last argument.

struct D2UnitStrc;

int sub_0000000140325140(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140325140
int sub_0000000140348650(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nRangeBonus, int* pRange);   // 0x0000000140348650
// iblis: differs this caller passes an out pointer for the range in the fourth argument (lea r9, [rsp + 0x40]); the other callers pass 0

// 0x000000014018AED0
bool sub_000000014018AED0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMargin)
{
    const int nDistance = sub_0000000140325140(pUnit, pTarget);
    int nRange = 0;
    sub_0000000140348650(pUnit, pTarget, 0, &nRange);
    return nDistance < nRange + nMargin;
}
