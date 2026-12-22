#include "D2Assert.h"

struct Game;
struct DynamicPath_14033DC20
{
    char pad000[0x381];
    bool bPending;                          // 0x381
};
struct Unit
{
    int type;                         // 0x00
    char pad04[0x34];
    DynamicPath_14033DC20* pDynamicPath;              // 0x38
};
int sub_000000014033DA50(Game* pGame, Unit* pUnit, void* p3, void* p4, unsigned short* pFirst, unsigned short* pSecond);   // 0x000000014033DA50
int sub_0000000140385130(Game* pGame, Unit* pUnit, unsigned short nFirst, unsigned short nSecond, int nFlag);   // 0x0000000140385130
void sub_000000014033B9A0(Unit* pUnit, DynamicPath_14033DC20* pDynamicPath);   // 0x000000014033B9A0

// Resolves the two ids for the unit, applies them and, when the unit's path was pending, finishes it. On failure the
// pending mark is cleared. Returns the error.
// 0x000000014033DC20
int sub_000000014033DC20(Game* pGame, Unit* pUnit, void* p3, void* p4, int nFlag)
// iblis: differs returns the error code, which callers declared as void ignore
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    DynamicPath_14033DC20* pDynamicPath = pUnit->pDynamicPath;
    unsigned short nFirst;
    unsigned short nSecond;
    int nError = sub_000000014033DA50(pGame, pUnit, p3, p4, &nFirst, &nSecond);
    if (!nError)
    {
        bool bPending = pDynamicPath->bPending;
        nError = sub_0000000140385130(pGame, pUnit, nFirst, nSecond, nFlag);
        if (!nError && bPending)
            sub_000000014033B9A0(pUnit, pDynamicPath);
    }
    if (nError)
        pDynamicPath->bPending = false;
    return nError;
}
