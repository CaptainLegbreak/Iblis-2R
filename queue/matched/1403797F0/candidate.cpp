#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc
{
    char unk0x00[0xB2];
    unsigned short nSoundId;                // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                 // 0xB8
    char unk0xC0[0x124 - 0xC0];
    unsigned int dwFlagEx;                  // 0x124
};

void sub_00000001403695F0(D2GameStrc* pGame);   // 0x00000001403695F0
void sub_0000000140360910(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140360910
void sub_00000001402D2280(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402D2280
void sub_000000014020F6F0(D2UnitStrc* pUnit);   // 0x000000014020F6F0
void sub_00000001402CFC20(D2UnitStrc* pUnit);   // 0x00000001402CFC20
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// 0x00000001403797F0
bool sub_00000001403797F0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001403695F0(pGame);
    sub_0000000140360910(pGame, pUnit);
    sub_00000001402D2280(pGame, pUnit, 0);
    sub_000000014020F6F0(pUnit);
    sub_00000001402CFC20(pUnit);
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pUnit;
    pUnit->nSoundId = 2;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
    return true;
}
