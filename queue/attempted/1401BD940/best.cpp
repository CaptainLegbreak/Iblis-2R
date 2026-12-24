// 0x00000001401BD940  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock). Creates a client missile from a unit toward a target's position, with the missile, its start
// position, skill and level from a parameter block. Missile and path names follow D2MOO (MIT); layout is x64
// (D2MissileStrc as in the verified 0x140522CD0).

#include "D2Assert.h"
struct D2DynamicPathStrc {char gap[2];unsigned short x;char gap4[2];unsigned short y;};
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

struct WarlockMissileArgs
{
    D2UnitStrc* pOrigin;                               // +0x00
    int nX;                                            // +0x08
    int nY;                                            // +0x0C
    int nSkillLevel;                                   // +0x10
    int nSkill;                                        // +0x14
    int nMissile;                                      // +0x18
};

__forceinline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
__forceinline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
D2UnitStrc* sub_00000001401B7760_CreateMissile(D2MissileStrc* pParams, int nUnused);   // 0x0000000140110210

// Non-original extraction into the supported ordinary CLIENTS coordinate accessor boundary.
__forceinline int CoordX(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nX;default:if(u->pDynamicPath)return PATH_GetXPosition(u->pDynamicPath);return 0;}}
__forceinline int CoordY(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nY;default:if(u->pDynamicPath)return PATH_GetYPosition(u->pDynamicPath);return 0;}}
struct CoordPair{int x,y;};
__forceinline void GetCoords(D2UnitStrc*u,CoordPair*out){out->x=CoordX(u);out->y=CoordY(u);}
// 0x00000001401BD940
void CreateMissileAtTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget, const WarlockMissileArgs* pArgs)
{
    if (!pTarget)
    {
        return;
    }
    if (!pArgs)
    {
        return;
    }

    CoordPair target;GetCoords(pTarget,&target);

    D2MissileStrc tParams{};
    tParams.dwFlags = 0x421;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pArgs->pOrigin;
    tParams.nX = pArgs->nX;
    tParams.nY = pArgs->nY;
    tParams.nSkill = pArgs->nSkill;
    tParams.nSkillLevel = pArgs->nSkillLevel;
    tParams.nMissile = pArgs->nMissile;
    tParams.nTargetX = target.x;
    tParams.nTargetY = target.y;
    sub_00000001401B7760_CreateMissile(&tParams, 0);
}
