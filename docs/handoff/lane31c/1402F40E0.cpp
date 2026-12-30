#include "D2Assert.h"

struct Game;
struct DynamicPath_1402F40E0
{
    char pad000[0x381];
    bool bPending;                          // 0x381
};
struct Unit
{
    int type;                         // 0x00
    char pad04[0x34];
    DynamicPath_1402F40E0* pDynamicPath;              // 0x38
};
int sub_00000001402F2CA0(Game* pGame, Unit* pUnit, void* p3, void* p4, void* pUnused, int* pFirst, int* pSecond);   // 0x00000001402F2CA0
int sub_00000001402F3DA0(Game* pGame, Unit* pUnit, int nFirst, int nSecond, int nFlag, unsigned char nMode);   // 0x00000001402F3DA0
void sub_00000001402F0D70(Unit* pUnit, DynamicPath_1402F40E0* pDynamicPath);   // 0x00000001402F0D70

// Resolves the two ids for the unit, applies them and, when the unit's path was pending, finishes it. On failure the
// pending mark is cleared. Returns the error.
// 0x00000001402F40E0
int sub_00000001402F40E0(Game* pGame, Unit* pUnit, void* p3, void* p4, int nFlag, unsigned char nMode)
// iblis: differs returns the error code, which callers declared as void ignore
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    DynamicPath_1402F40E0* pDynamicPath = pUnit->pDynamicPath;
    int nFirst;
    int nSecond;
    int nError = sub_00000001402F2CA0(pGame, pUnit, p3, p4, nullptr, &nFirst, &nSecond);
    if (!nError)
    {
        bool bPending = pDynamicPath->bPending;
        nError = sub_00000001402F3DA0(pGame, pUnit, nFirst, nSecond, nFlag, nMode);
        if (!nError && bPending)
            sub_00000001402F0D70(pUnit, pDynamicPath);
    }
    if (nError)
        pDynamicPath->bPending = false;
    return nError;
}
