// 0x000000014033A4F0  Source/D2Common/Skills/Skills.cpp
// Boolean wrapper over the corpse-selection check at 0x14033FBE0.

struct D2UnitStrc;

int sub_000000014033FBE0(D2UnitStrc* pUnit, int nValue); // 0x000000014033FBE0

// 0x000000014033A4F0
int sub_000000014033A4F0_IsCorpseSelectable(D2UnitStrc* pUnit, unsigned char nValue)
{
    return sub_000000014033FBE0(pUnit, nValue) != 0;
}
