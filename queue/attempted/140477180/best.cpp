#include "D2Assert.h"
struct Unit;struct Skill{char pad[0x14];int flags;};struct SkillList{char pad[0x18];Skill*used;};
struct Path{char pad[0x34];int count;char pad38[0x10];unsigned flags;int unknown4C;int type,previous;char pad58[0x18];Unit*target;char pad78[0x44];unsigned char maxDistance,distance;char padBE[6];int directionOffset;};
struct Unit{int type;char pad4[0x34];Path*path;char pad40[0xc0];SkillList*skills;};struct Game;
void sub_0000000140378760(Game*,Unit*); // 0x0000000140378760
// iblis: differs complete SUnit.cpp718 actual validation game/unit ABI; caller ignores result.
void sub_000000014026CD40(Path*,int); // 0x000000014026CD40
int sub_000000014026B2A0(Path*,Unit*,int,int); // 0x000000014026B2A0
// Actual four-slot retail path calculation adds final1, preserved; complete primary ordinary path calculation role.
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Skill* Used(Unit*u){if(!u)return nullptr;auto list=u->skills;if(!list)return nullptr;return list->used;}
// non-original: validated Win64 pointer identity value view from exact3B4750; same bits and accesses.
inline unsigned long long Target(Path*p,Unit*self){if(!p)return 0;auto word=reinterpret_cast<unsigned long long>(p->target);return word!=reinterpret_cast<unsigned long long>(self)?word:0;}
// Full actual SUnit.cpp754 getter includes refresh and exclusion before caller reloads its path.
inline Unit* GetTarget(Game*g,Unit*u){sub_0000000140378760(g,u);return reinterpret_cast<Unit*>(Target(UnitPath(u),u));}
// Full actual Path.cpp1896 AStar specialization. Type1 and known primary gaPathTypeFlags[1]=1900 / gaOffsetForPathType[1]=0.
inline void AStar(Path*p){p->flags=0x1900|(p->flags&0xfff800ff);p->type=1;p->directionOffset=0;D2_ASSERT(p->previous!=11);D2_ASSERT(p->previous!=8);}
// Complete primary SkillMonst.cpp863, anchored skill-start ordinal48.
// 0x0000000140477180
int sub_0000000140477180(Game*g,Unit*u,int skillId,int level){if(!GetTarget(g,u))return 0;auto path=u->path;if(!path)return 0;auto used=Used(u);if(!used)return 0;path->maxDistance=5;path->distance=5;sub_000000014026CD40(path,2);sub_000000014026B2A0(path,u,0,1);if(!path->count){AStar(path);sub_000000014026B2A0(path,u,0,1);if(!path->count)return 0;}used->flags=1;return 1;}
