// 0x000000014045A3A0  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 26 (Iblis-Codex MISSMODE_SrvDo26_Vines_PlagueVines): every few frames the vine
// leaves its first sub-missile where it is. Adapted from Iblis-Codex; D2R passes the cast id.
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
    char _unk0x40[0x6];
    short wHitSubMissile[4];                         // +0x46
    char _unk0x4E[0xE];
    int nSubMissileFrame[3];                         // +0x5C
    char _unk0x68[0x8];
    int n70;                                         // +0x70
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0xC];
    int nUnk78;                                        // +0x78
    unsigned char pad007c[0x10];
    bool bUnk8C;                               // +0x8C
    int nUnk90;                                    // +0x90
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*); // 0x00000001405371A0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
void sub_0000000140433700(D2GameStrc* pGame, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissile, int nX, int nY);   // 0x0000000140433700
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x000000014045A3A0
int MISSMODE_SrvDo26_Vines_PlagueVines(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2456 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile[0] == 0)
    {
        return 2;
    }

    const int nFrames = MISSILE_GetFramesElapsed(pMissile);
    const int nParam = pMissilesTxtRecord->nSubMissileFrame[0] < 1 ? 1 : pMissilesTxtRecord->nSubMissileFrame[0];
    if (!(nFrames % nParam))
    {
        const int nY = UNITS_GetClientY(pMissile);
        const int nX = UNITS_GetClientX(pMissile);
        const int nSubMissile = pMissilesTxtRecord->wSubMissile[0];
        const int nCastId = GetUnitCastId(pMissile);
        const int nSkillLevel = sub_00000001403BB470(pMissile);
        const int nSkillId = sub_00000001403BC450(pMissile);
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
        sub_0000000140433700(pGame, pOwner, nSkillId, nSkillLevel, nCastId, nSubMissile, nX, nY);
    }

    return sub_0000000140463100(pGame, pMissile);
}
