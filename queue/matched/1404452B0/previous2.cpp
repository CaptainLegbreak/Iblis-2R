// iblis: std:c++17
// Complete primarySkillSor FireWall +fullsupported553950. CurrentDWORDcount/versionassert, realCLIENTS/PATH/room-town semantics, full knownopaque gameplay APIs.
// Adapted from Iblis-Codex SKILLS_SrvDo024_FireWall (1.14d, Source/D2Game/SKILLS/SkillSor.cpp) and D2MOO (MIT): two
// fire wall missiles perpendicular to the caster's line to the target, with the wall's duration from dwCalc[0].
#include "D2Assert.h"

struct D2UnitStrc;struct MissileData{char gap[0x30];int step;};struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;char gap8[0x68];D2UnitStrc*target;};
struct D2ActiveRoomStrc;

struct StaticPath32Prefix
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char gap4[0xC];MissileData*data;char gap18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        StaticPath32Prefix* pStaticPath;               // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    char _unk0x6C[0x124];
    unsigned int dwCalc[1];                          // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;              // +0x1128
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
    unsigned char pad0044[0x2C];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

__forceinline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
__forceinline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
struct Record_1401B7560;
Record_1401B7560* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x000000014006CD90

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char version, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*);   // 0x0000000140407790

struct Tables{char gap[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslots/currentDWORDmissilecount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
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

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
inline int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char v){return Count(v);}
struct Level{char gap[0x1F8];int id;};struct Drlg{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];Drlg*drlg;};
inline int sub_00000001402F0750(D2ActiveRoomStrc*r){if(!r)return 0;switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int UNITS_GetPathTargetX(D2UnitStrc* pUnit);   // 0x000000014027DA70
int UNITS_GetPathTargetY(D2UnitStrc* pUnit);   // 0x000000014027DAD0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
__forceinline void sub_00000001403BD8A0(D2UnitStrc*u,int n){if(u&&u->dwUnitType==3){auto d=u->data;if(d){auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30);if(p)*p=n;}}}
int sub_00000001403B65F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x00000001403B65F0
void Validate(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs complete SUnit718/754 uses game/unit full2 physicalargs, staleonearg declaration loses unit.
// Non-original Win64 uintptr identity equality, no tags/extra accesses, same source pointer predicate.
__forceinline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);auto p=u->pDynamicPath;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140378CE0
int sub_0000000140445200(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140445200

// 0x00000001404452B0
int SKILLS_SrvDo024_FireWall(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    unsigned char const tArg1 = pGame->nItemsTxtVersion;
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(tArg1, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
    if (nMissileId < 0 || nMissileId >= Count(pGame->nItemsTxtVersion) || !sub_00000001403B65F0(pGame, pUnit, nMissileId))
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nX = 0;
    int nY = 0;
    if (pTarget)
    {
        nX = CLIENTS_GetUnitX(pTarget);
        nY = CLIENTS_GetUnitY(pTarget);
    }
    else
    {
        nX = UNITS_GetPathTargetX(pUnit);
        nY = UNITS_GetPathTargetY(pUnit);
    }

    if (!nX || !nY)
    {
        return 0;
    }

    D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pUnit);
    if (sub_00000001402F0750(COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY)))
    {
        return 0;
    }

    const int nFrames = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nFrames > 0)
    {
        SUNIT_IterateUnitsOfType(pGame, 3, pUnit, sub_0000000140445200);
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x21;
    missileParams.pOwner = pUnit;
    missileParams.nX = nX;
    missileParams.nY = nY;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;

    const int nDiffX = CLIENTS_GetUnitX(pUnit) - nX;
    const int nDiffY = CLIENTS_GetUnitY(pUnit) - nY;

    missileParams.nTargetX = nX - nDiffY;
    missileParams.nTargetY = nY + nDiffX;
    D2UnitStrc* pMissile = Create(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nFrames);
    }

    missileParams.nTargetX = nX + nDiffY;
    missileParams.nTargetY = nY - nDiffX;
    pMissile = Create(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nFrames);
    }

    const int nMissileB = pSkillsTxtRecord->wSrvMissileB;
    if (!(nMissileB >= 0 && nMissileB < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nItemsTxtVersion)))
        return 1;
    missileParams.nMissile = nMissileB;
    missileParams.dwFlags = 1;
    missileParams.nTargetX = 0;
    missileParams.nTargetY = 0;
    pMissile = Create(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nFrames);
    }
    
    return 1;
}
