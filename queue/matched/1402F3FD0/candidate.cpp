#include "D2Assert.h"

struct Game;
struct DynamicPath_1402F3FD0
{
    char pad000[0x381];
    bool bPending;                          // 0x381
};
struct Unit
{
    int type;                         // 0x00
    char pad04[0x34];
    DynamicPath_1402F3FD0* pDynamicPath;              // 0x38
};
int sub_00000001402F25E0(Game* pGame, Unit* pUnit, void* p3, void* p4, unsigned short* pFirst, unsigned short* pSecond);   // 0x00000001402F25E0
int sub_00000001402F3940(Game* pGame, Unit* pUnit, unsigned short nFirst, unsigned short nSecond, int nFlag);   // 0x00000001402F3940
void sub_00000001402F0D70(Unit* pUnit, DynamicPath_1402F3FD0* pDynamicPath);   // 0x00000001402F0D70

// Resolves the two ids for the unit, applies them and, when the unit's path was pending, finishes it. On failure the
// pending mark is cleared. Returns the error.
// 0x00000001402F3FD0
int sub_00000001402F3FD0(Game* pGame, Unit* pUnit, void* p3, void* p4, int nFlag)
// iblis: differs returns the error code, which callers declared as void ignore
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    DynamicPath_1402F3FD0* pDynamicPath = pUnit->pDynamicPath;
    unsigned short nFirst;
    unsigned short nSecond;
    int nError = sub_00000001402F25E0(pGame, pUnit, p3, p4, &nFirst, &nSecond);
    if (!nError)
    {
        bool bPending = pDynamicPath->bPending;
        nError = sub_00000001402F3940(pGame, pUnit, nFirst, nSecond, nFlag);
        if (!nError && bPending)
            sub_00000001402F0D70(pUnit, pDynamicPath);
    }
    if (nError)
        pDynamicPath->bPending = false;
    return nError;
}
