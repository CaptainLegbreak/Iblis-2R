// 0x0000000140454D30  Source/D2Game/Missiles/MissMode.cpp
// D2R-only server missile do function 37 (missiles.txt pSrvDoFunc), used by miasmaboltcloudmaker: on the frames
// the record names (+0x5C/+0x60/+0x64) it drops the matching sub-missile (+0x3A/+0x3C/+0x3E, when positive) at
// the missile's position for its owner (0x140433700), then moves as 0x140463100 does. The position reads are
// CmnAccess.h's inline accessors (Y read first, as in the verified 0x14051FAA0).
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile[3];                            // +0x3A
    char _unk0x40[0x1C];
    int nSubMissileFrame[3];                         // +0x5C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
D2UnitStrc* sub_0000000140490300_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
void sub_0000000140433700(D2GameStrc* pGame, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissile, int nX, int nY);   // 0x0000000140433700
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// d2match: context DropSubMissile
// One of the record's three timed sub-missiles; the original repeats this block for each
static __forceinline void DropSubMissile(D2GameStrc* pGame, D2UnitStrc* pMissile, const D2MissilesTxt* pMissilesTxtRecord, int i)
{
    if (pMissilesTxtRecord->wSubMissile[i] > 0 && MISSILE_GetFramesElapsed(pMissile) == pMissilesTxtRecord->nSubMissileFrame[i])
    {
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pMissile);
        int nY;
        switch (static_cast<int>(pMissile->dwUnitType))
        {
        case 2:
        case 4:
        case 5:
            nY = pMissile->pStaticPath->nY;
            break;
        default:
            nY = pMissile->pDynamicPath ? PATH_GetYPosition(pMissile->pDynamicPath) : 0;
            break;
        }

        int nX;
        switch (pMissile->dwUnitType)
        {
        case 2:
        case 4:
        case 5:
            nX = pMissile->pStaticPath->nX;
            break;
        default:
            nX = pMissile->pDynamicPath ? PATH_GetXPosition(pMissile->pDynamicPath) : 0;
            break;
        }

        const int nSubMissile = pMissilesTxtRecord->wSubMissile[i];
        const int nCastId = GetUnitCastId(pMissile);
        const int nSkillLevel = sub_00000001403BB470(pMissile);
        const int nSkillId = sub_00000001403BC450(pMissile);
        D2UnitStrc* pOwner = sub_0000000140490300_GetOwner(pGame, pMissile);
        sub_0000000140433700(pGame, pOwner, nSkillId, nSkillLevel, nCastId, nSubMissile, nX, nY);
    }
}

// 0x0000000140454D30
int sub_0000000140454D30(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 6709 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    DropSubMissile(pGame, pMissile, pMissilesTxtRecord, 0);
    DropSubMissile(pGame, pMissile, pMissilesTxtRecord, 1);
    DropSubMissile(pGame, pMissile, pMissilesTxtRecord, 2);
    return sub_0000000140463100(pGame, pMissile);
}
