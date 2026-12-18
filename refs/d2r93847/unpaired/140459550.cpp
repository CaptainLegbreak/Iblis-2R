// 0x0000000140459550  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 16 (Iblis-Codex MISSMODE_SrvDo16_FrozenOrbNova): for its first frames the missile
// turns its heading by 45 degrees every few frames, which makes it spiral. Adapted from Iblis-Codex.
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
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
int sub_00000001403BC280(D2UnitStrc* pMissile);   // 0x00000001403BC280
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x0000000140340E70
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140459550
int MISSMODE_SrvDo16_FrozenOrbNova(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2062 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pRecord)
    {
        return 2;
    }

    const int nPeriod = pRecord->nSubMissileFrame[1] < 1 ? 1 : pRecord->nSubMissileFrame[1];
    const int nFrames = MISSILE_GetFramesElapsed(pMissile);
    if (nFrames < pRecord->nSubMissileFrame[0] && !(nFrames % nPeriod))
    {
        int nX = sub_00000001403BC0A0(pMissile);
        int nY = sub_00000001403BC280(pMissile);
        // The quadrant tests all end in the same quarter turn (shape from Diablo II Hausos 1.00, MIT, as in
        // Iblis-Codex): the compiler folds them, but they leave a conditional move behind.
        int nRotX;
        int nRotY;
        if (nX > 0)
        {
            if (nY > 0)
            {
                nRotX = -nY;
                nRotY = nX;
            }
            else
            {
                nRotX = -nY;
                nRotY = nX;
            }
        }
        else
        {
            nRotX = -nY;
            nRotY = nX;
        }

        nX = (nRotX + nX) / 2;
        nY = (nRotY + nY) / 2;
        const int nTargetY = UNITS_GetClientY(pMissile) + nY;
        const int nUnitX = UNITS_GetClientX(pMissile);
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
        PATH_SetTargetPoint(pPath, nUnitX + nX, nTargetY);
        sub_0000000140340E70(sub_000000014034AE80(pMissile), pMissile, 0, 1);
        sub_00000001403BD8A0(pMissile, nX);
        sub_00000001403BDA20(pMissile, nY);
        return sub_0000000140463100(pGame, pMissile);
    }

    return sub_0000000140463100(pGame, pMissile);
}
