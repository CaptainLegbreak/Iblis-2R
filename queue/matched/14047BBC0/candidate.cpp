#include "D2Assert.h"
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct D2ActiveRoomStrc;
struct Path{unsigned fx,fy;char p8[0x70-8];D2UnitStrc*target;};struct StaticPath{char p[0x10];int x,y;};
struct MonsterData{char p[0x12];unsigned char variant;};struct StatList;struct D2UnitStrc{int type,classId;char p8[0x10-8];MonsterData*monster;char p18[0x38-0x18];union{Path*path;StaticPath*staticPath;};char p40[0x88-0x40];StatList*stats;char p90[0x124-0x90];unsigned flags,flagsEx,context;char p130[0x1BD-0x130];unsigned char version;};
struct SkillRecord{char p[0x24];unsigned char flags;char p25[0x68-0x25];short missile;};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs complete source SUnit.cpp754 calls real ValidateTargetUnit with game/unit; weak one-formal declaration in matched46FF40 discarded physical unit slot.
inline D2UnitStrc* PathTarget(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;return p->target;}
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);auto target=PathTarget(u);if(target==u)return nullptr;return target;}
// Non-original inlining request for the actual source coordinate accessor observed inlined repeatedly in retail.
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return (unsigned short)(u->path->fx>>16);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return (unsigned short)(u->path->fy>>16);return 0;}}
struct Record_1400DD730;
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
D2UnitStrc* sub_00000001403AF750(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x1403AF750
struct Tables{char p[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->count;}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char p48[0x68-0x48];int castId;char p6C[4];int initializer,initArg;char p78[0x98-0x78];};
D2UnitStrc* Create(D2GameStrc*,D2MissileStrc*); // 0x140407790
int TargetXY(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x1403B4750
// Fires the skill's missile, or the one of the monster's own variant, at the unit's target.
// 0x000000014047BBC0
int sub_000000014047BBC0(D2GameStrc* g, D2UnitStrc* u, int skill, int level)
{
    auto r = reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version, skill));
    if (!r)
        return 0;
    if (!Target(g, u))
        return 0;
    int id = r->missile;
    if (id < 0 || id >= Count(g->version))
        return 0;
    if (u->type == 1 && u->monster)
    {
        const int own = id + u->monster->variant;
        if (own >= Count(g->version))
            return 0;
        id = own;
    }
    if (!sub_00000001400DD730(g->version, id))
        return 0;
    u->flags |= 0x40;
    if (r->flags & 2)
    {
        D2MissileStrc p = {};
        p.flags = 0x420;
        p.owner = u;
        p.origin = u;
        p.skill = skill;
        p.level = level;
        p.castId = u->context;
        p.x = X(u);
        p.y = Y(u);
        p.missile = id;
        if (TargetXY(g, u, &p.targetX, &p.targetY))
        {
            Create(g, &p);
        }
    }
    else
        sub_00000001403AF750(g, id, u, skill, level, u->context, 0, 0, 0, 0, 0);
    return 1;
}
