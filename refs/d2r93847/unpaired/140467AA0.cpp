// 0x0000000140467AA0  Source/D2Game/Missiles/MissMode.cpp
// D2R: whether a missile may hit a unit: the unit must be targetable (0x14034FD10, 0x14034F5A0), pass the game's
// next-hit table for the missile's cast when the record asks for it (+0x1B0; as in the verified 0x1405210F0), not
// be in the missile's list of units already hit (0x1403BE5B0), and be hostile to the owner (0x14048E460) unless
// the record (+0x1AF) lets the missile hit anyone.
#include "D2Assert.h"

struct D2UnitStrc;
struct NextHitTableStrc
{
    char _unk0x00[8];
};

struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                                 // +0x170
    char _unk0x174[0x1AA80 - 0x174];
    NextHitTableStrc tNextHit;                       // +0x1AA80
};

struct D2MissilesTxt
{
    char _unk0x00[0x1AF];
    unsigned char n1AF;                              // +0x1AF
    unsigned char n1B0;                              // +0x1B0
};

int sub_000000014034FD10(D2UnitStrc* pUnit);   // 0x000000014034FD10
int sub_000000014034F5A0(D2UnitStrc* pUnit);   // 0x000000014034F5A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int sub_0000000140324A50(NextHitTableStrc* pTable, int nCastId, int nTargetId, int nTargetType, int nGameFrame);   // 0x0000000140324A50
int sub_00000001403BE5B0(D2UnitStrc* pMissile, D2UnitStrc* pUnit);   // 0x00000001403BE5B0
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460

// 0x0000000140467AA0
int sub_0000000140467AA0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pOwner, D2UnitStrc* pUnit, const D2MissilesTxt* pMissilesTxtRecord)
{
    if (!sub_000000014034FD10(pUnit) || !sub_000000014034F5A0(pUnit))
    {
        return 0;
    }

    if (pMissilesTxtRecord->n1B0)
    {
        const int nGameFrame = pGame->dwGameFrame;
        const int nUnitType = UNITS_GetUnitType(pUnit);
#line 244 "D2Game\\src\\Missiles\\MissMode.cpp"
        const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
        const int nCastId = GetUnitCastId(pMissile);
        if (!sub_0000000140324A50(&pGame->tNextHit, nCastId, nUnitId, nUnitType, nGameFrame))
        {
            return 0;
        }
    }

    if (sub_00000001403BE5B0(pMissile, pUnit))
    {
        return 0;
    }

    if (pOwner && !sub_000000014048E460(pGame, pOwner, pUnit) && !pMissilesTxtRecord->n1AF)
    {
        return 0;
    }

    return 1;
}
