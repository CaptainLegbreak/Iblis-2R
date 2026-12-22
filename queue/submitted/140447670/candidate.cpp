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

struct Skill{char gap[0x84];unsigned range;};
struct Level{char gap[0x1f8];int id;};struct Drlg{char gap[0x90];Level*level;};struct RoomEx{char gap[0x18];Drlg*drlg;};
inline bool Town(RoomEx*r){if(!r)return false;int level=r->drlg->level->id;switch(level){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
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




void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs this unit declares it on its own view of the same types
void Validate(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs actual ordinary game/unit validation inputs both retained.
int Eval(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent ordinary caster pointer/formula bits, allfive slots.
int Hostile(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,bool); // 0x0000000140379B10
RoomEx* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// iblis: differs actual ordinary pointer-prefix room result.
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);auto p=u->pDynamicPath;if(!p)return nullptr;auto word=(unsigned long long)p->target;return (D2UnitStrc*)(word!=(unsigned long long)u?word:0);}
// Labelled Win64 pointer identity view; no tags/extra reads.
inline int Distance(int x,int y,int tx,int ty){const int dx=tx-x,dy=ty-y;return dx*dx+dy*dy;}
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_140447670 { D2UnitStrc* value; };
// Full actual SkillAss890 ordinary target+town test.
// 0x0000000140447670
int SKILLS_SrvSt22_PsychicHammer(D2GameStrc*g, Param1_140447670 u_p, int skill, int level){ D2UnitStrc* u = u_p.value;auto t=Target(g,u);if(t&&!Town(UNITS_GetRoom(u))&&!Town(UNITS_GetRoom(t))){switch(t->dwUnitType){case 0:case 1:return 1;default:return 0;}}return 0;}
