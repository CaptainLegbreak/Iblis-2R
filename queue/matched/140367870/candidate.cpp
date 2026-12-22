extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0

struct Game_140367870
{
    char pad00[0x168];
    int nPending;                           // 0x168
};

struct Owner_140367870
{
    char pad00[0x08];
    Game_140367870* pGame;                  // 0x08
    char pad10[0x03];
    unsigned char nState;                   // 0x13
    char pad14[0x2F0 - 0x14];
    int nKind;                              // 0x2F0
};

inline int GetKindIndex(int nKind)
{
    switch (nKind)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 8:
        return 7;
    case 9:
        return 8;
    case 11:
        return 10;
    case 12:
        return 11;
    case 13:
        return 12;
    case 14:
        return 13;
    case 16:
        return 14;
    case 17:
        return 15;
    case 18:
        return 16;
    case 19:
        return 17;
    case 20:
        return 18;
    case 21:
        return 19;
    case 24:
        return 21;
    case 25:
        return 22;
    case 26:
        return 23;
    case 27:
        return 24;
    case 29:
        return 25;
    case 30:
        return 26;
    case 31:
        return 27;
    case 32:
        return 28;
    case 33:
        return 29;
    case 34:
        return 30;
    case 35:
        return 31;
    case 36:
        return 32;
    case 37:
        return 33;
    case 38:
        return 34;
    case 39:
        return 35;
    case 40:
        return 36;
    case 10:
        return 9;
    case 22:
        return 20;
    default:
        return -1;
    }
}

// 0x0000000140367870
void sub_0000000140367870(Owner_140367870* pOwner, int nState, void* pArg, UnitCallback_140378CE0 pfnCallback, char nIterate)
{
    if (nState == 13)
    {
        int nIndex = GetKindIndex(pOwner->nKind);
        if (nIndex == pOwner->pGame->nPending)
            pOwner->pGame->nPending = -1;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    }

    pOwner->nState = (unsigned char)nState;
    if (nIterate == 1)
    {
        D2_ASSERT(pfnCallback);
        SUNIT_IterateUnitsOfType((D2GameStrc*)pOwner->pGame, 0, pArg, pfnCallback);
    }
}
