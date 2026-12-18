// 0x000000014045B0B0  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo30_RabiesPlague (1.14d, Source/D2Game/MISSILES/MissMode.cpp) and D2MOO
// (MIT): the plague carried by a rabid unit. It follows its carrier, drops a sub-missile near it every dwParam[0]
// frames and gives that missile the remaining time of the owner's rabies state.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SeedStrc;
struct sub_00000001402F5800_Record;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0xA2];
    short wAuraTargetState;                          // +0xA2
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile[3];                            // +0x3A
    char _unk0x40[0x1C];
    int dwParam[4];                                  // +0x5C
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006C[0x2C];
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BC280(D2UnitStrc* pMissile);   // 0x00000001403BC280
int sub_00000001403BC190(D2UnitStrc* pMissile);   // 0x00000001403BC190
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
void sub_0000000140466A40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x0000000140466A40
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_0000000140103930(D2SeedStrc* pSeed, int nMax);   // 0x0000000140103930
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F5800(const sub_00000001402F5800_Record* pRecord);   // 0x00000001402F5800
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam1, int nParam2);   // 0x00000001404639A0

// 0x000000014045B0B0
int MISSMODE_SrvDo30_RabiesPlague(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2841 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile[0] < 0)
    {
        return 2;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, sub_00000001403BC450(pMissile));
    if (!pSkillsTxtRecord)
    {
        return 2;
    }

    const int nTargetGUID = sub_00000001403BC280(pMissile);
    const int nTargetType = sub_00000001403BC190(pMissile);
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, nTargetType, nTargetGUID);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pTarget || !pOwner || sub_000000014034C2C0(pOwner) || MISSILE_GetFramesLeft(pMissile) < 0)
    {
        sub_00000001404639A0(pGame, pMissile, 0, 1);
        return 2;
    }

    sub_0000000140466A40(pGame, pMissile, SUNIT_GetOwner(pGame, pMissile));
    const int nFrames = pMissilesTxtRecord->dwParam[0] < 1 ? 1 : pMissilesTxtRecord->dwParam[0];
    if (!(MISSILE_GetFramesElapsed(pMissile) % nFrames))
    {
        D2MissileStrc missileParams = {};
        missileParams.dwFlags = 2;
        missileParams.nMissile = pMissilesTxtRecord->wSubMissile[0];
        missileParams.pOwner = pTarget;
        missileParams.pOrigin = pMissile;
        missileParams.nSkill = sub_00000001403BC450(pMissile);
        missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
        missileParams.nCastId = GetUnitCastId(pMissile);
        const int nRange = pMissilesTxtRecord->dwParam[1];
        missileParams.nTargetX = sub_0000000140103930(UNITS_GetSeed(pTarget), 2 * nRange + 1) - nRange;
        missileParams.nTargetY = sub_0000000140103930(UNITS_GetSeed(pTarget), 2 * nRange + 1) - nRange;
        D2UnitStrc* pSubMissile = sub_00000001405371A0(pGame, &missileParams);
        if (pSkillsTxtRecord->wAuraTargetState > 0)
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pOwner, pSkillsTxtRecord->wAuraTargetState);
            if (pSubMissile && pStatList)
            {
                sub_00000001403BD8A0(pSubMissile, sub_00000001402F5800(reinterpret_cast<const sub_00000001402F5800_Record*>(pStatList)));
            }
        }
    }

    sub_0000000140463100(pGame, pMissile);
    return 1;
}
