// Full permitted supported557C10/current Strafe. All inlined ordinary helper bodies source-proven; canonical current creator/weapon/stat APIs retained.
// 0x0000000140421ED0  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo012_Strafe (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one
// arrow at the remembered target (or the next one in range), carrying dwCalc[1] as its damage bonus and, in D2R, the
// shooter's attack rating; while arrows remain the next target is picked and the animation rewound by
// skillstxt +0x1CC percent of the frames before the first event.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2AnimDataRecordStrc
{
    char _unk0x00[0x8];
    unsigned int dwFrames;                           // +0x08
    char _unk0x0C[0x4];
    unsigned char nFrameFlags[1];                    // +0x10
};

struct D2SkillStrc;struct SkillList{char gap[0x18];D2SkillStrc*used;};struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct D2UnitStrc{unsigned dwUnitType;int classId,id,mode;char gap10[0x28];union{D2DynamicPathStrc*pDynamicPath;D2StaticPathStrc*pStaticPath;};char gap40[0x30];D2AnimDataRecordStrc*pAnimData;char gap78[0x10];StatList*stats;char gap90[0x70];SkillList*skills;char gap108[0xb5];unsigned char version;};
struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    char _unk0x6C[0x18];
    unsigned int dwAuraRangeCalc;                    // +0x84
    char _unk0x88[0x108];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0x2C];
    int nScaleMax;                                   // +0x1CC
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    char _unk0x28[0x4];
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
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
    int nLoops;                                      // +0x44
    unsigned char pad0048[0x10];
    int nToHit;                                      // +0x58
    unsigned char pad005C[0x14];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140067390
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
int sub_000000014028D240(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
D2UnitStrc* sub_00000001403625B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001403625B0
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140237D10
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140368A20
void* sub_000000014023B720(void*); // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x000000014022D2B0
inline int UNITS_GetWeaponClass(D2UnitStrc*u){auto item=static_cast<D2UnitStrc*>(sub_000000014023B720(u));if(!item)return 0;return sub_000000014022D2B0(item->version,item->classId);}
struct Tables{char gap[0x1160];int count;};struct Slot{Tables*tables;void*unused;};extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs canonical16Bslots, observed signedDWORDmissilecount1160.
inline int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
inline int UNITS_GetUnitType(D2UnitStrc*u){D2_ASSERT(u);if(u)return u->dwUnitType;return 6;}
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto rec=sub_00000001400DD5D0(u->version,id);if(!rec)return 0;return sub_000000014020BB70(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(rec));}
D2UnitStrc* sub_00000001403AEEA0(D2GameStrc*, D2MissileStrc*);   // 0x00000001403AEEA0
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);if(u)return u->id;return-1;}
void D2GAME_SKILLS_RewindSkillEx(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFlags);   // 0x000000014032DCA0
inline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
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

inline unsigned int UNITS_GetFramesBeforeFirstEvent(const D2UnitStrc* pUnit)
{
    const D2AnimDataRecordStrc* pAnimData = pUnit->pAnimData;
    unsigned int nFrame = 0;
    for (; nFrame < pAnimData->dwFrames; ++nFrame)
    {
        if (pAnimData->nFrameFlags[nFrame])
        {
            break;
        }
    }

    return nFrame;
}

inline int SKILLS_GetScaleMax(unsigned char nDataSet, int nSkillId)
{
    int nParam = 0;
    if (const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId))
    {
        nParam = pSkillsTxtRecord->nScaleMax;
    }

    return nParam;
}

// 0x0000000140421ED0
int SKILLS_SrvDo012_Strafe(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nRange = sub_000000014028D240(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    if (pSkill->nParam1 <= 0)
    {
        return 0;
    }

    const int nTargetGUID = pSkill->nTargetGUID;
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, pSkill->nTargetType, nTargetGUID);
    if (!pTarget)
    {
        pTarget = sub_00000001403625B0(pGame, pUnit, 0, 0, nRange, 3, nTargetGUID, nullptr);
    }

    if (pTarget)
    {
        UNITS_SetTargetUnit(pUnit, pTarget);
    }

    int nX = 0;
    int nY = 0;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 1;
    }

    int nMissile = pSkillsTxtRecord->wSrvMissileA;
    if (UNITS_GetWeaponClass(pUnit) != 1 && pSkillsTxtRecord->wSrvMissileB >= 0)
    {
        nMissile = pSkillsTxtRecord->wSrvMissileB;
    }

    // Old debug missile-range assert is absent in current retail sites; ordinary validity return below remains.
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    const int nDamage = sub_000000014028D240(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x21;
    missileParams.pOwner = pUnit;
    missileParams.nX = UNITS_GetClientX(pUnit);
    missileParams.nY = UNITS_GetClientY(pUnit);
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissile;
    missileParams.nTargetX = nX;
    missileParams.nTargetY = nY;
    missileParams.nInitFunc = 4;
    missileParams.nInitArg = nDamage;

    const int nToHit = UNITS_GetUnitType(pUnit) == 0 ? SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel) : STATLIST_UnitGetStatValue(pUnit, 19, 0);
    if (nToHit)
    {
        missileParams.dwFlags |= 0x1000;
        missileParams.nToHit = nToHit;
    }

    sub_00000001403AEEA0(pGame, &missileParams);

    if (--pSkill->nParam1 <= 0)
    {
        return 0;
    }

    D2UnitStrc* pNextTarget = sub_00000001403625B0(pGame, pUnit, 0, 0, nRange, 3, pTarget ? UNITS_GetUnitId(pTarget, __FILE__, __LINE__) : -1, nullptr);
    if (pNextTarget)
    {
        pSkill->nTargetType = UNITS_GetUnitType(pNextTarget);
        pSkill->nTargetGUID = UNITS_GetUnitId(pNextTarget, __FILE__, __LINE__);
        const unsigned int nFrames = UNITS_GetFramesBeforeFirstEvent(pUnit);
        D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, nFrames * (100 - SKILLS_GetScaleMax(pGame->nDataSet, nSkillId)) / 100);
    }

    return 1;
}
