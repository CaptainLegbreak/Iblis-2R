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

void sub_00000001403B5320(D2GameStrc* pGame);   // 0x00000001403B5320
void sub_00000001403AC620(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403AC620
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80
void sub_0000000140255EB0(D2UnitStrc* pUnit);   // 0x0000000140255EB0
void sub_0000000140318BC0(D2UnitStrc* pUnit);   // 0x0000000140318BC0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// 0x00000001403C54C0
bool sub_00000001403C54C0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001403B5320(pGame);
    sub_00000001403AC620(pGame, pUnit);
    sub_000000014031BC80(pGame, pUnit, 0);
    sub_0000000140255EB0(pUnit);
    sub_0000000140318BC0(pUnit);
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pUnit;
    pUnit->nSoundId = 2;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
    return true;
}
