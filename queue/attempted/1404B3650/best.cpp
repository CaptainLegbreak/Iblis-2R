#include "D2Assert.h"
struct D2GameStrc;
struct Seed_1404B3650
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char aUnknown04[0x24];
    Seed_1404B3650 pSeed;                   // 0x28
};
struct ModeChange
{
    void* reserved0;
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;
    void* extra1;
    void* extra2;
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, ModeChange* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nValue);   // 0x00000001403E4A40
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs this caller passes the target unit where others pass 0, a full 64-bit value
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

struct Call_1404B3650
{
    char aUnknown00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char aUnknown18[0x24 - 0x18];
    int bNear;                              // 0x24
};

inline Seed_1404B3650* GetSeed_1404B3650(D2UnitStrc* pUnit)
{
    return &pUnit->pSeed;
}
inline unsigned int Roll_1404B3650(D2UnitStrc* pUnit)
{
    unsigned long long nNext = (unsigned long long)pUnit->pSeed.nLow * 0x6AC690C5ull + pUnit->pSeed.nHigh;
    pUnit->pSeed.nLow = (unsigned int)nNext;
    pUnit->pSeed.nHigh = (unsigned int)(nNext >> 32);
    return (unsigned int)nNext;
}

// Near the target: attack it four times in five; otherwise walk to it half the time; else wait 10 frames.
// 0x00000001404B3650
void sub_00000001404B3650(D2GameStrc* pGame, D2UnitStrc* pUnit, Call_1404B3650* pCall)
{
    D2UnitStrc* pTarget = pCall->pTarget;
    const int bNear = pCall->bNear;
    D2_ASSERT(pUnit);
    if (bNear)
    {
        if ((int)(Roll_1404B3650(pUnit) % 100) < 80)
        {
            ModeChange tChange;
            sub_00000001403E5120(pUnit, 4, &tChange);
            tChange.target = pTarget;
            sub_00000001403E4A40(pGame, &tChange, 1);
            return;
        }
    }
    else if ((int)(Roll_1404B3650(pUnit) % 100) < 50)
    {
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, 10);
}
