// Complete primarySkillAma579 and fullsupported557840. Actual pure Skills2994/3012 vector helpers, no crypto. CLIENTS no-unitassert/PATHassert/currentDWORDcount preserved.
// Adapted from Iblis-Codex SKILLS_SrvDo008_MultipleShot_Teeth_ShockWave (1.14d, Source/D2Game/SKILLS/SkillAma.cpp)
// and D2MOO (MIT): dwCalc[0] missiles fanned out along the perpendicular of the shot, the dwCalc[2] middle ones
// active from the start and the outer ones from dwCalc[1]. D2R adds an init argument from the skill's fifth calc.
#include "D2Assert.h"

struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;};

struct StaticPath32Prefix
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    int classId;char gap8[0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        StaticPath32Prefix* pStaticPath;               // +0x38
    };
char gap40[0xE4];unsigned flags;char gap128[0x95];unsigned char version;
};

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    char _unk0x6C[0x124];
    unsigned int dwCalc[3];                          // +0x190
    int nNextHitDelayCalc;                           // +0x19C
    int dwCalc1A0;                                   // +0x1A0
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
    int _unk0x48[3];
    int nActivateFrame;                              // +0x54
    int _unk0x58;
    int nRange;                                      // +0x5C
    int _unk0x60[4];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

__forceinline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
__forceinline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x000000014006CD90
// iblis: differs this unit declares it on its own view of the same types
struct Tables{char gap[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslots/currentDWORDmissilecount1160.
inline int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
__forceinline void sub_00000001403376D0(int*x,int*y){int d=*x**x+*y**y;if(d<4){*x<<=2;*y<<=2;d=*x**x+*y**y;}if(d<16){*x<<=1;*y<<=1;}}
__forceinline void sub_0000000140337750(int*x,int*y){int a=*y,b=-*x;while(a*a+b*b>3){a/=2;b/=2;}*x=a;*y=b;}
void* Weapon(void*); // 0x00000001402826C0
unsigned short WeaponClass(unsigned char,unsigned); // 0x0000000140273EC0
inline int UNITS_GetWeaponClass(D2UnitStrc*u){auto item=(D2UnitStrc*)Weapon(u);if(item)return WeaponClass(item->version,item->classId);return 0;}
// Complete primaryUnits2998+current matched273EC0 record-class wrapper, no invented typeguard.
inline void UNITS_SetUnitFlag40(D2UnitStrc*u,int set){if(u){if(set)u->flags|=0x40;else u->flags&=~0x40u;}}
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs this unit declares it on its own view of the same types
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) int D2GAME_GetXAndYFromTargetUnit(GamePrefix* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
// iblis: differs this unit declares it on its own view of the same types
D2UnitStrc* Create(GamePrefix*, D2MissileStrc*);   // 0x0000000140407790
// iblis: differs this unit declares it on its own view of the same types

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

// 0x000000014046CB30
int SKILLS_SrvDo008_MultipleShot_Teeth_ShockWave(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 1;
    }

    const int nTotal = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    int nDx = nX - CLIENTS_GetUnitX(pUnit);
    int nDy = nY - CLIENTS_GetUnitY(pUnit);
    sub_00000001403376D0(&nDx, &nDy);
    sub_0000000140337750(&nDx, &nDy);
    nX += -(nDx * nTotal / 2);
    nY += -(nDy * nTotal / 2);

    int nMissile = pSkillsTxtRecord->wSrvMissileA;
    if (UNITS_GetWeaponClass(pUnit) != 1 && pSkillsTxtRecord->wSrvMissileB >= 0)
    {
        nMissile = pSkillsTxtRecord->wSrvMissileB;
    }

    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->version))
    {
        return 0;
    }

    int nActive = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    if (!nActive)
    {
        nActive = nTotal;
    }

    D2MissileStrc missile = {};
    missile.dwFlags = 0x820;
    missile.pOwner = pUnit;
    missile.pOrigin = pUnit;
    missile.nSkill = nSkillId;
    missile.nSkillLevel = nSkillLevel;
    missile.nMissile = nMissile;
    missile.nActivateFrame = sub_00000001402C1610(pGame->version, missile.pOwner, pSkillsTxtRecord->dwCalc[1], missile.nSkill, missile.nSkillLevel);
    missile.nInitArg = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc1A0, nSkillId, nSkillLevel);
    if (missile.nInitArg)
    {
        missile.nInitFunc = 4;
    }

    const int nOutside = (nTotal - nActive) / 2;
    missile.dwFlags |= 0x20000;
    for (int i = 0; i < nOutside; ++i)
    {
        missile.nTargetX = nX;
        missile.nTargetY = nY;
        Create(pGame, &missile);
        nX += nDx;
        nY += nDy;
    }

    missile.dwFlags &= ~0x20000u;
    for (int i = 0; i < nActive; ++i)
    {
        missile.nTargetX = nX;
        missile.nTargetY = nY;
        Create(pGame, &missile);
        nX += nDx;
        nY += nDy;
    }

    missile.dwFlags |= 0x20000;
    const int nRemaining = nTotal - nOutside - nActive;
    for (int i = 0; i < nRemaining; ++i)
    {
        missile.nTargetX = nX;
        missile.nTargetY = nY;
        Create(pGame, &missile);
        nX += nDx;
        nY += nDy;
    }

    return 1;
}
