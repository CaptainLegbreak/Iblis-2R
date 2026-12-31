#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;char gap8[0x68];D2UnitStrc* target;};

struct StaticPath32Prefix
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct SkillList;struct Stats;struct Event;
struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        StaticPath32Prefix* pStaticPath;               // +0x38
    };
char gap40[0x48];Stats*stats;char gap90[0x70];SkillList*skills;char gap108[0x1c];unsigned flags;char gap128[0x20];Event*events;char gap150[0x6d];unsigned char version;
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
    char _unk0x107[0x69];
    int frame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    char _unk0x6A[0x126];
    unsigned int dwCalc[4];                          // +0x190
};

struct Record_1400C5F30
{
    char _unk0x00[0xC0];
    unsigned char nVel;                              // +0xC0
    unsigned char nVelLev;                           // +0xC1
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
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

__forceinline int CLIENTS_GetUnitX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if(pUnit->pDynamicPath)return pUnit->pDynamicPath->x;return 0;
    }
}

__forceinline int CLIENTS_GetUnitY(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if(pUnit->pDynamicPath)return pUnit->pDynamicPath->y;return 0;
    }
}



struct Record_1401B7560;
Record_1401B7560* GetSkill(unsigned char,int); // 0x0000000140067390
void Validate(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs actual SUnit718/754 uses both ordinary game and unit inputs.
D2UnitStrc* Create(D2GameStrc*,D2MissileStrc*); // 0x00000001403AEEA0
struct Tables{char gap[0x1128];int count;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs actual DWORD missilecount1160 within canonical sixteen-byte slots.
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->count;}
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);auto p=u->pDynamicPath;if(!p)return nullptr;auto word=(unsigned long long)p->target;return (D2UnitStrc*)(word!=(unsigned long long)u?word:0);}
// Non-original Win64 identity view preserves ordinary target pointer equality, no tags/extra accesses.
extern "C" int __cdecl abs(int);
#define Abs abs

// Full primary SkillMonst1098 GargoyleTrap; supported ordinary CLIENTS getters and actual target-validation wrapper.
// 0x000000014042C5F0
int SKILLS_SrvDo093_GargoyleTrap(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto row=(const D2SkillsTxt*)GetSkill(g->nItemsTxtVersion,skill);if(!row)return 0;const int missile=row->wSrvMissileA;if(missile<0||missile>=Count(g->nItemsTxtVersion))return 0;if(u)u->flags|=0x40;auto target=Target(g,u);if(!target)return 0;const int tx=CLIENTS_GetUnitX(target),ty=CLIENTS_GetUnitY(target),ux=CLIENTS_GetUnitX(u),uy=CLIENTS_GetUnitY(u);int x=tx,y=ty,i=4;if(Abs(tx-ux)<Abs(ty-uy)){x=ux;do{if(x>tx)--x;else if(x<tx)++x;}while(--i>0);}else{y=uy;do{if(y>ty)--y;else if(y<ty)++y;}while(--i>0);}D2MissileStrc m={};const int dx=x-ux,dy=y-uy;m.dwFlags=3;m.pOwner=u;m.nX=ux+dx/6-1;m.nY=uy+dy/6-1;m.nTargetX=dx;m.nTargetY=dy;m.nSkill=skill;m.nSkillLevel=level;m.nMissile=missile;Create(g,&m);return 1;}

