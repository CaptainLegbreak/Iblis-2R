#include "D2Assert.h"

extern "C" void* _ReturnAddress();
#pragma intrinsic(_ReturnAddress)
namespace Fog
{
static __declspec(noinline) const char* FOG_GetReturnAddress();
}
// The verified leaf, kept here so the compiler sees that it leaves the registers alone, as the original's
// whole-program build did.
// 0x000000014074FF70
const char* Fog::FOG_GetReturnAddress()
{
    return static_cast<const char*>(_ReturnAddress());
}
#define FOG_GetReturnAddress() Fog::FOG_GetReturnAddress()

struct D2UnitStrc;
struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;char gap8[8];unsigned short tx,ty;char gap14[0x5c];D2UnitStrc* target;};

struct StaticPath32Prefix
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct Used{char gap[0x14];int flags;char gap18[0x14];int type,id;};struct SkillList{char gap[0x18];Used*used;};struct Stats;struct Event;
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



void Validate(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs complete source-known game/unit validation inputs.
inline Used* UsedSkill(D2UnitStrc*u){D2_ASSERT(u);auto l=u->skills;if(l)return l->used;return nullptr;}
inline D2DynamicPathStrc* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);auto p=UnitPath(u);auto target=p?p->target:nullptr;return target!=u?target:nullptr;}
// Labelled Win64 identity view, no tags or extra reads.
inline void SetTarget(D2DynamicPathStrc*p,D2UnitStrc*u){p->target=u;}
inline void SetPoint(D2DynamicPathStrc*p,int x,int y){ if(!p)return;p->tx=(unsigned short)x;p->ty=(unsigned short)y;p->target=nullptr; }
// Full supported57DC60 +primarySkillMonst1905, full actual path accessors, distinct current parameters3/4.
// 0x000000014042EDC0
int SKILLS_SrvSt54_DiabRun(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto used=UsedSkill(u);if(!used)return 0;auto t=Target(g,u);if(!t)return 0;used->flags=0;used->type=t->dwUnitType;used->id=*((int*)t+2);SetTarget(UnitPath(u),nullptr);const int y=CLIENTS_GetUnitY(t),x=CLIENTS_GetUnitX(t);SetPoint(UnitPath(u),x,y);return 1;}
