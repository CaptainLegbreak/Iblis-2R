// iblis: std:c++17
#include "D2Assert.h"
// argument 5 of sub_000000014024CFD0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it

struct D2DynamicPathStrc
{
    char _unk0x00[0x80];
    float fUnitSize;                       // 0x80
    float fNewDirection;                    // 0x84
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                         // 0x0C
    char _unk0x10[0x28];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    void* p40;                              // 0x40
    char _unk0x48[0x10];
    int n58;                                // 0x58
};

void sub_000000014024CFD0(D2UnitStrc* pUnit, int* pType, int* pClassId, int* pMode, int nUnused);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the types; same registers and sizes

inline D2DynamicPathStrc* UnitPath(D2UnitStrc* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->dwUnitType != 5);
    return u->pDynamicPath;
}

inline void PATH_SetDirection(D2DynamicPathStrc* pPath, unsigned char nDirection)
{
    if (!pPath)
        return;
    pPath->fUnitSize = (float)(nDirection & 0x3F);
    pPath->fNewDirection = (float)(nDirection & 0x3F);
}

// 0x00000001400F4690
// Turns a unit when its direction changed, for the modes of a player or a monster that allow it.
void sub_00000001400F4690(D2UnitStrc* pUnit, int nDirection, int nOld, int nNew, int bTurn)
{
    if (!bTurn)
        return;
    int nType, nClassId, nMode;
    if (!pUnit)
    {
        nType = 6;
        nClassId = -1;
        nMode = 0;
    }
    else
    {
        nType = pUnit->dwUnitType;
        nClassId = pUnit->dwClassId;
        nMode = ((unsigned int)nType <= 1 && pUnit->p40) ? pUnit->n58 : pUnit->mode;
    }
    sub_000000014024CFD0(pUnit, &nType, &nClassId, &nMode, 0);
    switch (nType)
    {
    case 0:
        if ((nMode == 0 || nMode == 17) && nOld != nNew)
            PATH_SetDirection(UnitPath(pUnit), (unsigned char)nDirection);
        break;
    case 1:
        if ((nMode == 0 || nMode == 12) && nOld != nNew)
            PATH_SetDirection(UnitPath(pUnit), (unsigned char)nDirection);
        break;
    }
}
