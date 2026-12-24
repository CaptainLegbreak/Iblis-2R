// WholeprimarySkillAma and fullsupported1405562B0; real CLIENTS coordinate wrappers, PATH assertions, currentDWORDcount/versionassert. StaticPath32Prefix explicitint-coordinateview, distinct from unrelatedpackedshortpath.
struct D2UnitStrc;
// D2R Amazon server skill do-function 11 (SkillAma.cpp): hits the target, then fires dwCalc[0] copies of the skill's
// missile from the target away from the caster (to the point mirrored through the target). Unit X/Y getters and
// the missile parameters as in verified 0x140557510.
#include "D2Assert.h"

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[1];                          // +0x190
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
    unsigned char pad0044[0x2C];
    int nInitFunc;                                      // +0x70
    int nInitArg;                                      // +0x74
    unsigned char pad0078[0x20];
};

inline void UNITS_SetUnitFlag40(D2UnitStrc*u,int set){if(u){if(set)u->flags|=0x40;else u->flags&=~0x40u;}}
void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x0000000140067390
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);auto p=u->pDynamicPath;auto target=p?p->target:nullptr;if(target!=u)return target;return nullptr;}
void sub_000000014034FC30(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30
int sub_000000014028D240(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
inline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
int sub_00000001403FDFD0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001403FDFD0
struct Tables{char gap[0x1160];int count;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs canonical16Bslots/currentDWORDcount1160.
inline int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
D2UnitStrc* sub_00000001403AEEA0(GamePrefix* pGame, D2MissileStrc* pParams); // 0x00000001403AEEA0

inline int CLIENTS_GetUnitX(const D2UnitStrc* pUnit)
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

inline int CLIENTS_GetUnitY(const D2UnitStrc* pUnit)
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

// 0x0000000140421B80
int SKILLS_SrvDo011_ChargedStrike(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    sub_000000014034FC30(pGame, pUnit, pTarget, 0, true);
    const int nCount = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nTargetX = 2 * nX - CLIENTS_GetUnitX(pUnit);
    const int nTargetY = 2 * nY - CLIENTS_GetUnitY(pUnit);

    const int nMissile = sub_00000001403FDFD0(pUnit, nSkillId);
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->version))
    {
        return 0;
    }

    D2MissileStrc tParams = {};
    tParams.nX = nX;
    tParams.nTargetX = nTargetX;
    tParams.nY = nY;
    tParams.nMissile = nMissile;
    tParams.nSkill = nSkillId;
    tParams.nTargetY = nTargetY;
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nInitFunc = 1;
    for (int i = 0; i < nCount; ++i)
    {
        tParams.nInitArg = i;
        sub_00000001403AEEA0(pGame, &tParams);
    }

    return 1;
}
