// 0x000000014045B360  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 31 (Iblis-Codex MISSMODE_SrvDo31_WakeOfDestructionMaker_BaalColdMaker): each time the
// missile enters a new subtile it sends the record's first sub-missile to both sides of its target offset, then
// handles its collision. Body adapted from Iblis-Codex.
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
    char _unk0x4E[0x22];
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
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140381810(D2DynamicPathStrc* pPath);   // 0x0000000140381810
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam1, int nParam2);   // 0x00000001404639A0
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
int sub_00000001403BC280(D2UnitStrc* pMissile);   // 0x00000001403BC280

// 0x000000014045B360
int MISSMODE_SrvDo31_WakeOfDestructionMaker_BaalColdMaker(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2902 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile[0] < 0)
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        sub_00000001404639A0(pGame, pMissile, 0, 0);
        return 2;
    }

    if (sub_0000000140381810(sub_000000014034AE80(pMissile)))
    {
        const int nTargetX = sub_00000001403BC0A0(pMissile);
        const int nTargetY = sub_00000001403BC280(pMissile);
        D2MissileStrc missileParams = {};
        missileParams.dwFlags = 2;
        missileParams.pOwner = pOwner;
        missileParams.pOrigin = pMissile;
        missileParams.nSkill = sub_00000001403BC450(pMissile);
        missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
        missileParams.nCastId = GetUnitCastId(pMissile);
        missileParams.nMissile = pMissilesTxtRecord->wSubMissile[0];
        missileParams.nTargetX = nTargetX;
        missileParams.nTargetY = nTargetY;
        sub_00000001405371A0(pGame, &missileParams);
        missileParams.nTargetX = -nTargetX;
        missileParams.nTargetY = -nTargetY;
        sub_00000001405371A0(pGame, &missileParams);
    }

    return sub_0000000140463100(pGame, pMissile);
}
