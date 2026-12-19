#include "D2Assert.h"
// Full ordinary SkillMonst.cpp2338 ConsumeCorpse, table14164C9F0 slot108. D2R detaches known minion ownership before room-delete/removal; matched339C50/339DC0 sources establish this extension.
struct Game{char p[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400F94C0;struct Object_1402019A0;struct D2UnitStrc;struct D2GameStrc;struct D2ActiveRoomStrc;
struct Ai{char p[0x60];Game*game;int id,type;};struct Monster{char p[0x38];Ai*ai;};struct Unit;struct Path{char p[0x70];Unit*target;};
struct Unit{int type,classId,id,mode;Monster*monster;char p18[0x38-0x18];Path*path;char p40[0x88-0x40];StatList*stats;char p90[0x1BD-0x90];unsigned char version;};
struct SkillRecord{char p[0x190];int formula;};struct MonsterInfo{char p[0xC];int hirelingType;};
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
void Validate(Game*,Unit*); // 0x140378760
// iblis: differs complete SUnit.cpp754/718 source call preserves game/unit physical inputs versus weak single-formal declarations.
MonsterInfo* Info(unsigned char,int,int); // 0x1402B5C00
int MaxLife(Unit*); // 0x140256210
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
// iblis: differs true submitted getter returns the located unit; weak void declarations discard result.
void sub_0000000140339C50(D2UnitStrc*); // 0x140339C50
void sub_0000000140339DC0(D2UnitStrc*); // 0x140339DC0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
void DeleteRecord(D2ActiveRoomStrc*,int,int); // 0x14023CB20
void Remove(Game*,Unit*); // 0x1403757F0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
void SetStat(Unit*,int,int,unsigned short); // 0x140254410
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
inline int Total(Unit*u,int stat){auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;return sub_0000000140250F10(s,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline Ai* Control(Unit*u){if(!u||u->type!=1)return nullptr;auto d=u->monster;if(!d)return nullptr;return d->ai;}
inline Unit* MinionOwner(Unit*u){const int type=u?u->type:6;if(type!=1)return nullptr;auto ai=Control(u);if(!ai||!ai->game)return nullptr;return reinterpret_cast<Unit*>(sub_00000001403772D0(reinterpret_cast<D2GameStrc*>(ai->game),ai->type,ai->id));}
inline int Hireling(Unit*u){auto r=Info(u->version,u->version!=1,u->classId);if(!r)return 0;return r->hirelingType;}
// Non-original signed64 snapshot view: v originates from a signed32 MaxLife result; all scalar predicates/fallback arithmetic retain the original32-bit width.
inline int Ratio(long long v,int m,int d){if(!d)return 0;if((int)v>0x100000){if(d<=((int)v>>4))return m*((int)v/d);return(int)(v*(long long)m/d);}if(m>0x10000){if(d>(m>>4))return(int)(v*(long long)m/d);return (int)v*(m/d);}return m*(int)v/d;}
// Actual ordinary clamp value semantics; const-reference return boundaries preserve the scalar comparisons without extra storage.
inline const int& Min(const int&a,const int&b){return a<b?a:b;}inline const int& Max(const int&a,const int&b){return a>b?a:b;}
// 0x14047B8F0
int ConsumeCorpse(Game*g,Unit*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(!r)return 0;auto target=Target(g,u);if(target&&target->type==1&&!Hireling(target)&&target->mode==12){long long life=MaxLife(target);auto owner=MinionOwner(target);if(owner&&owner->type==1){if(owner==target)sub_0000000140339DC0(reinterpret_cast<D2UnitStrc*>(target));else sub_0000000140339C50(reinterpret_cast<D2UnitStrc*>(target));}DeleteRecord(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(target)),1,target->id);Remove(g,target);int hp=Total(u,6);int max=MaxLife(u);if((int)life>0){int percent=sub_00000001402C1610(g->version,reinterpret_cast<Object_1402019A0*>(u),r->formula,skill,level);hp+=Ratio(life,percent,100);hp=Min(Max(hp,1),max);SetStat(u,6,hp,0);}return 1;}return 0;}
