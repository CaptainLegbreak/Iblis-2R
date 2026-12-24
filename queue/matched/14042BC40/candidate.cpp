#include "D2Assert.h"
// Full ordinary SkillMonst.cpp911 SwarmMove, anchored skill table14164C9F0 slot90.
struct D2GameStrc { char reserved[0x106]; unsigned char version; };
struct Skill { char reserved[0x14]; int flags; };
struct Skills { char reserved[0x18]; Skill* used; };
struct D2UnitStrc { char reserved[0x4C]; int frame, sequence; char gap54[0x100-0x54]; Skills* skills; };
struct SkillRecord { char reserved[0x190]; int calc0, calc1; };
struct Object_1401B5340;
void* sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
inline Skill* Used(D2UnitStrc* unit) {
    D2_ASSERT(unit);
    auto skills=unit->skills;
    if (!skills) return nullptr;
    return skills->used;
}
inline int Flags(Skill* skill) { if (!skill) return 0; return skill->flags; }
inline void SetFlags(Skill* skill,int value) { if (skill) skill->flags=value; }
inline int Evaluate(D2GameStrc* game,D2UnitStrc* unit,int formula,int id,int level) {
    return sub_000000014028D240(game->version,reinterpret_cast<Object_1401B5340*>(unit),formula,id,level);
}
// Non-original result boundary joins the real animation-frame publication and the actual success return.
inline int Frame(D2UnitStrc* unit,int frame) {
    unit->frame=(frame<<8)+(unsigned char)unit->frame;
    unit->sequence=unit->frame;
    return 1;
}
// Full primary SkillMonst.cpp911 and actual versioned Evaluate helper ABI.
// 0x14042BC40
int SwarmMove(D2GameStrc*g,D2UnitStrc*u,int id,int level){auto rec=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,id));if(!rec)return 0;auto skill=Used(u);if(!skill)return 0;if(Flags(skill)&2){SetFlags(skill,0);return Frame(u,Evaluate(g,u,rec->calc1,id,level));}return Frame(u,Evaluate(g,u,rec->calc0,id,level));}
