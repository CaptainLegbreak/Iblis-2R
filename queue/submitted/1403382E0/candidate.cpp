#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x158 - 0x10];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pUnitList[5][128];          // 0x2230
    D2UnitStrc* pSpecialList;               // 0x3630
};

void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0

// Removes every unit from a game that ends: the lists of monsters, objects, players, items not in another unit's
// slots, missiles, and the special list.
// 0x00000001403382E0
void sub_00000001403382E0(D2GameStrc* pGame)
{
    for (long long i = 0; i < 128; ++i)
    {
        D2_ASSERT(i < 128);
        D2UnitStrc* pUnit = pGame->pUnitList[1][i];
        while (pUnit)
        {
            D2UnitStrc* pNext = pUnit->pListNext;
            pGame->pUnitList[1][i] = pNext;
            Remove(pGame, pUnit);
            pUnit = pNext;
        }
    }
    for (long long i = 0; i < 128; ++i)
    {
        D2_ASSERT(i < 128);
        D2UnitStrc* pUnit = pGame->pUnitList[2][i];
        while (pUnit)
        {
            D2UnitStrc* pCurrent = pUnit;
            pUnit = pUnit->pListNext;
            Remove(pGame, pCurrent);
        }
    }
    for (long long i = 0; i < 128; ++i)
    {
        D2_ASSERT(i < 128);
        D2UnitStrc* pUnit = pGame->pUnitList[0][i];
        while (pUnit)
        {
            D2UnitStrc* pCurrent = pUnit;
            pUnit = pUnit->pListNext;
            Remove(pGame, pCurrent);
        }
    }
    for (long long i = 0; i < 128; ++i)
    {
        D2UnitStrc* pUnit = pGame->pUnitList[3][i];
        while (pUnit)
        {
            if (pUnit->mode != 6)
            {
                Remove(pGame, pUnit);
                pUnit = pGame->pUnitList[3][i];
            }
            else
                pUnit = pUnit->pListNext;
        }
    }
    for (long long i = 0; i < 128; ++i)
    {
        D2_ASSERT(i < 128);
        D2UnitStrc* pUnit = pGame->pUnitList[4][i];
        while (pUnit)
        {
            D2UnitStrc* pCurrent = pUnit;
            pUnit = pUnit->pListNext;
            Remove(pGame, pCurrent);
        }
    }
    D2_ASSERT(pGame);
    D2UnitStrc* pUnit = pGame->pSpecialList;
    while (pUnit)
    {
        D2UnitStrc* pCurrent = pUnit;
        pUnit = pUnit->pListNext;
        Remove(pGame, pCurrent);
    }
    pGame->pSpecialList = nullptr;
}
