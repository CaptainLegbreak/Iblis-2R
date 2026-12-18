// 0x00000001403494F0  D2Common\src\Units\Units.cpp
// From Iblis-Codex's UNITS_GetAnimOrSeqMode (Source/D2Common/UNITS/Units.cpp), with D2R's assert before the guard.
#include "D2Assert.h"

struct D2AnimSeqTxt;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
};

struct D2UnitStrc
{
    int dwUnitType;                 // +0x00
    char _unk0x04[0x8];
    int dwAnimMode;                 // +0x0C
    char _unk0x10[0x30];
    D2AnimSeqTxt* pAnimSeq;         // +0x40
    char _unk0x48[0x10];
    int dwSeqMode;                  // +0x58
};

inline D2AnimSeqTxt* UNITS_GetAnimSeq(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_PLAYER || pUnit->dwUnitType == UNIT_MONSTER)
    {
        return pUnit->pAnimSeq;
    }

    return 0;
}

// 0x00000001403494F0
int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit)
{
#line 2770 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
    {
        return 0;
    }

    if (UNITS_GetAnimSeq(pUnit))
    {
        return pUnit->dwSeqMode;
    }

    return pUnit->dwAnimMode;
}
