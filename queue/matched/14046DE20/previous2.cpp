// WholeprimarySkillAma and fullsupported140557510; real CLIENTS coordinate wrappers, PATH assertions, currentDWORDcount/versionassert. StaticPath32Prefix explicitint-coordinateview, distinct from unrelatedpackedshortpath.
struct D2UnitStrc;
// 0x000000014046DE20  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo014_LightningStrike (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT):
// hits the target, then sends the skill's missile from it to the next unit in range (dwCalc[0]), the bolt lasting
// dwCalc[1] frames. D2R hands the new missile to the skill-missile hook (0x1403F97C0) with the caster's target.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[2];                          // +0x190
};

struct MissileData{char gap[0x30];int step;};
struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;char gap8[0x68];D2UnitStrc*target;};
struct StaticPath32Prefix
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    int classId,id,mode;MissileData*data;char gap18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        StaticPath32Prefix* pStaticPath;               // +0x38
    };
char gap40[0xE4];unsigned flags;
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
    unsigned char pad0044[0x54];
};

struct Record_1401B7560;
Record_1401B7560* SKILLS_GetSkillsTxtRecord(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
struct Game;
struct Unit;
void Validate(Game*, Unit*);   // 0x0000000140378760
inline D2UnitStrc* PathTargetUnit(D2DynamicPathStrc*p){if(!p)return nullptr;return p->target;}
__forceinline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){Validate(reinterpret_cast<Game*>(g),reinterpret_cast<Unit*>(u));D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);auto t=PathTargetUnit(u->pDynamicPath);return t!=u?t:nullptr;}
struct GamePrefix;
void Drain(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nItemsTxtVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);return u->id;}
inline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
D2UnitStrc* sub_00000001403AE2C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001403AE2C0
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0
struct Tables{char gap[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslots/currentDWORDcount1160.
inline int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x0000000140407790
inline void sub_00000001403BD8A0(D2UnitStrc*u,int n){if(u&&u->dwUnitType==3){auto d=u->data;if(d){auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30);if(p)*p=n;}}}
void sub_00000001403F97C0(D2UnitStrc* pUnit, D2UnitStrc** ppMissile, bool bArg, D2UnitStrc* pTarget, void* pArg, unsigned short nArg);   // 0x00000001403F97C0

__forceinline int CLIENTS_GetUnitX(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if(pUnit->pDynamicPath)return PATH_GetXPosition(pUnit->pDynamicPath);return 0;
    }
}

__forceinline int CLIENTS_GetUnitY(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if(pUnit->pDynamicPath)return PATH_GetYPosition(pUnit->pDynamicPath);return 0;
    }
}

// 0x000000014046DE20
int SKILLS_SrvDo014_LightningStrike(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    Drain(reinterpret_cast<GamePrefix*>(pGame), pUnit, pTarget, 0, true);
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    const int nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    D2UnitStrc* pNextTarget = sub_00000001403AE2C0(pGame, pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget), nRange, 3, nTargetGUID, nullptr);
    if (!pNextTarget)
    {
        return 0;
    }

    const int nMissile = sub_00000001404495E0(pUnit, nSkillId);
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nItemsTxtVersion))
    {
        return 0;
    }

    const int nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x20;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pTarget;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    tParams.nTargetX = CLIENTS_GetUnitX(pNextTarget);
    tParams.nTargetY = CLIENTS_GetUnitY(pNextTarget);
    D2UnitStrc* pMissile = Create(pGame, &tParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nDuration);
        sub_00000001403F97C0(pUnit, &pMissile, true, SKILLS_GetTargetUnit(pGame, pUnit), nullptr, 0);
    }

    return 1;
}
