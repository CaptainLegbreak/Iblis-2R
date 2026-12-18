// 0x000000014045DDB0  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 4 (Iblis-Codex MISSMODE_SrvHit04_ExplodingArrow_FreezingArrow_
// RoyalStrikeMeteorCenter): creates the record's hit sub-missiles; with the first hit parameter set each one hits
// the unit at once and is removed (D2R asserts that only missile 563 does that). Adapted from Iblis-Codex.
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

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, int nParam2);   // 0x00000001404639A0
// iblis: differs the third argument is the unit hit (mov r8, r15), a pointer
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0

// 0x000000014045DDB0
int MISSMODE_SrvHit04_ExplodingArrow_FreezingArrow_RoyalStrikeMeteorCenter(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 4048 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    D2MissileStrc missileParams = {};
    missileParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
    missileParams.pOrigin = pMissile;
    missileParams.nSkill = sub_00000001403BC450(pMissile);
    missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
    missileParams.nCastId = GetUnitCastId(pMissile);
    for (int i = 0; i < 4; ++i)
    {
        if (pMissilesTxtRecord->wHitSubMissile[i] > 0)
        {
            missileParams.nMissile = pMissilesTxtRecord->wHitSubMissile[i];
            D2UnitStrc* pHitSubMissile = sub_00000001405371A0(pGame, &missileParams);
            if (pHitSubMissile && pMissilesTxtRecord->n70 > 0)
            {
                sub_00000001404639A0(pGame, pHitSubMissile, pUnit, 1);
                if (missileParams.nMissile != 563)
                {
                    if ([](...) -> bool
                    {
#line 4079 "D2Game\\src\\Missiles\\MissMode.cpp"
                        static D2AssertSite site = { __FILE__, __LINE__, "\"Seems we have another missile class (%i) that is using this hit function to try to create and immediately kill a missile. Any follow up missiles this creates shouldn't reference the missile to be removed as the source.\"", "Assertion Failed" };
                        return D2_ReportAssertMessage(&site, "Seems we have another missile class (%i) that is using this hit function to try to create and immediately kill a missile. Any follow up missiles this creates shouldn't reference the missile to be removed as the source.");
                    }())
                        __debugbreak();
                }

                sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pHitSubMissile);
            }
        }
    }

    return 3;
}
