#include "D2Assert.h"

struct Path_1400B33E0;
struct Unit_1400B33E0;

struct PathEntry_1400B33E0
{
    char _unk0x00[0xC];
    int nValue;                             // 0x0C
    char _unk0x10[0x1C];
};

struct PathInfo_1400B33E0
{
    char _unk0x000[0x160];
    int nIndex;                             // 0x160
    unsigned char bActive;                  // 0x164
};

struct Path_1400B33E0
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x8];
    int nStaticX;                           // 0x10 (static path)
    int nStaticY;                           // 0x14
    char _unk0x18[0x28];
    Unit_1400B33E0* pOwner;                 // 0x40
    unsigned int dwFlags;                   // 0x48
    char _unk0x4C[0x33C];
    PathInfo_1400B33E0* pInfo;              // 0x388
};

struct Unit_1400B33E0
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x30];
    Path_1400B33E0* pPath;                  // 0x38
    char _unk0x40[0x17D];
    unsigned char nDataVersion;             // 0x1BD
};

struct MonStats_1400B33E0
{
    char _unk0x00[0xF0];
    unsigned char nFlags;                   // 0xF0
};

struct Settings_1400B33E0
{
    char _unk0x00[0xC];
    int nValue;                             // 0x0C
};

// The arguments of a move event.
struct MoveArgs_1400B33E0
{
    int nX;                                 // 0x00
    int _unk0x04;
    int nY;                                 // 0x08
    int _unk0x0C[3];
    int bMonster;                           // 0x18
    int _unk0x1C;
    int nSpeed;                             // 0x20
    int _unk0x24;
    int nRange;                             // 0x28
    int _unk0x2C[3];
};

MonStats_1400B33E0* sub_0000000140067150(unsigned char nVersion, int nClassId);   // 0x0000000140067150
Unit_1400B33E0* sub_000000014006B290(int nKey);   // 0x000000014006B290
void sub_00000001400B2F80(Unit_1400B33E0* pUnit, unsigned short nX, unsigned short nY, int nMode, int nArg4, int nArg5);   // 0x00000001400B2F80
int sub_00000001400B5960(int nEvent, Unit_1400B33E0* pUnit, MoveArgs_1400B33E0* pArgs, int nValue, int nAltValue);   // 0x00000001400B5960
extern int g_0000000141DD2314;   // 0x0000000141DD2314
extern Settings_1400B33E0* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline int GetX_1400B33E0(Unit_1400B33E0* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticX;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosX;
        return 0;
    }
}

static __forceinline int GetY_1400B33E0(Unit_1400B33E0* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosY;
        return 0;
    }
}

static __forceinline int Abs_1400B33E0(int n)
{
    return n < 0 ? -n : n;
}

// Moves a unit to (nX, nY) when it is more than one tile away (monsters only when their stats allow it); otherwise
// clears its path's moving flag.
// 0x00000001400B33E0
void sub_00000001400B33E0(Unit_1400B33E0* pUnit, int nX, int nY, int bDirect)
{
    int bFar = 0;
    if (Abs_1400B33E0(nX - GetX_1400B33E0(pUnit)) > 1)
        bFar = 1;
    if (Abs_1400B33E0(nY - GetY_1400B33E0(pUnit)) > 1)
        bFar = 1;

    int bCanMove = 1;
    if (pUnit->dwUnitType == 1)
    {
        MonStats_1400B33E0* pMonStats = sub_0000000140067150(pUnit->nDataVersion, pUnit->dwClassId);
        bCanMove = pMonStats ? pMonStats->nFlags & 4 : 0;
    }
    if (bCanMove && bFar)
    {
        MoveArgs_1400B33E0 tArgs;
        int nEvent = 1;
        tArgs.nX = nX;
        tArgs.nY = nY;
        switch (pUnit->dwUnitType)
        {
        case 0:
            if (pUnit != sub_000000014006B290(g_0000000141DD2314))
            {
                if (bDirect)
                {
                    sub_00000001400B2F80(pUnit, (unsigned short)nX, (unsigned short)nY, 2, 0, 0);
                    return;
                }
                nEvent = 0x17;
            }
            break;
        case 1:
            tArgs.bMonster = 1;
            break;
        }
        tArgs.nSpeed = 100;
        tArgs.nRange = 15;
        sub_00000001400B5960(nEvent, pUnit, &tArgs, 0, 0);
        return;
    }

    Path_1400B33E0* pPath = pUnit->pPath;
    pPath->dwFlags &= ~0x20u;
    Unit_1400B33E0* pOwner = pPath->pOwner;
    if (pOwner && pOwner->dwUnitType == 0 && (pPath->dwFlags & 0x10))
    {
        PathInfo_1400B33E0* pInfo = pPath->pInfo;
        if (pInfo && pInfo->bActive)
        {
            if (!((PathEntry_1400B33E0*)pInfo)[pInfo->nIndex].nValue)
                ((PathEntry_1400B33E0*)pInfo)[pInfo->nIndex].nValue = g_0000000141D22448->nValue;
        }
    }
}
