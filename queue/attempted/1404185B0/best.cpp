#include "D2Assert.h"
// Ordinary source-known skill callbacks; table14164C9F0, complete Codex SkillDruid/SkillAss bodies.
struct D2GameStrc{char p[0x106];unsigned char version;};struct Unit;struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short pad,x,pad4,y;char p8[0x70-8];Unit*target;};struct StaticPath{char p[0x10];int x,y;};
struct Stats{char p[0x1C];int flags;char p20[0xB30-0x20];unsigned states[1];};
struct Unit{int type,classId,id,mode;void*data;char p18[0x28-0x18];unsigned low,high;char p30[8];union{Path*path;StaticPath*staticPath;};char p40[0x4C-0x40];int anim,sequence,speed;char p58[4];int frame,previous,frameCount;char p68[0x88-0x68];Stats*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx,context;char p130[0x1BD-0x130];unsigned char version;};
struct SkillRecord{char p[0x68];short missile;char p6A[0x80-0x6A];int auraLen;char p84[0xA0-0x84];short auraState,auraTarget;char pA4[0x190-0xA4];int calc0,calc1;};
struct Tables{char p[0x2D0];int stateCount;char p2D4[0xF98-0x2D4];unsigned long long monsterCount;char pFA0[0x1160-0xFA0];int missileCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
void* sub_0000000140067390(unsigned char,int); // 0x140067390
// Non-original inlining request for actual dataset accessor, whose version assertions are present in this retail function.
__forceinline Tables* Data(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
void Validate(D2GameStrc*,Unit*); // 0x14032D070
// iblis: differs complete GetTargetUnit SUnit754 calls real Validate718 with game/unit; weak one-formal old declaration discarded unit input.
struct Record_1400670E0;Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x1400670E0
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
unsigned sub_0000000140255660(D2UnitStrc*,int); // 0x140255660
struct StatList;struct Curse{Unit*caster;Unit*target;int skill,level,duration,stat,value,state;void*remove;};
StatList* Apply(Curse*); // 0x140363230
// iblis: differs complete primary ApplyStateEffect and current RAX consumer establish real StatList* return/48B Curse view versus weak void(Event*) declaration; no body/clobber model.
void AuraStats(Unit*,StatList*,SkillRecord*,int,int); // 0x14041B5C0
void Shapeshift(D2GameStrc*,Unit*,Unit*,int,int); // 0x140418220
// Physical retail game/owner/target/skill/level order, preserving all five actual source inputs.
inline Unit* Target(D2GameStrc*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
// Complete SUnit1446 dead predicate with observed D2R non-character extension using its actual flagsEx4000000 bit.
inline bool Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return(u->flagsEx&0x4000000)!=0;}}
struct MonRecord{char p[0x32];short base;};
// Complete actual nested CUnit571/580 record/base getter boundaries, including their genuine outer type guard.
inline int MonBase(unsigned char version,int id){auto r=reinterpret_cast<MonRecord*>(sub_00000001400670E0(version,id));if(!r)return id;return r->base;}
inline int Base(Unit*u){if(u&&u->type==1)return MonBase(u->version,u->classId);return -1;}
// Actual source CUnit639 validation boundary; retail dataset context supplied by caller.
inline int ValidBase(int id,unsigned char version){if(id>=0&&id<(int)Data(version)->monsterCount)return id;return -1;}
inline unsigned Random(Unit*u){unsigned long long seed=(unsigned long long)u->low*0x6AC690C5+u->high;u->low=(unsigned)seed;u->high=(unsigned)(seed>>32);return(unsigned)seed;}
inline int Evaluate(D2GameStrc*g,Unit*u,int formula,int skill,int level){return sub_000000014028D240(g->version,reinterpret_cast<Object_1401B5340*>(u),formula,skill,level);}
// Actual SkillDruid770 helper with retail versioned table/formula adaptation.
inline void ApplyAura(D2GameStrc*g,Unit*u,Unit*target,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,skill));if(!r)return;Curse c;c.value=0;c.remove=nullptr;c.caster=u;c.target=target;c.skill=skill;c.level=level;c.duration=Evaluate(g,u,r->auraLen,skill,level);c.stat=-1;c.state=r->auraTarget;auto list=Apply(&c);if(list)AuraStats(u,list,r,skill,level);}
// Complete SkillDruid849, ordinary source table slot131.
// 0x1404185B0
int OverseerWhip(D2GameStrc*g,Unit*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,skill));if(!r)return 0;if(r->auraTarget<0||r->auraTarget>=Data(g->version)->stateCount)return 0;auto target=Target(g,u);if(target&&!Dead(target)){bool skip=true;if(target->type==1){int base=Base(target);if(ValidBase(base,g->version)==453){int chance=Evaluate(g,u,r->calc0,skill,level);int roll=(int)(Random(u)%100);skip=roll<chance;}}if(skip||sub_0000000140255660(reinterpret_cast<D2UnitStrc*>(target),r->auraTarget))ApplyAura(g,u,target,skill,level);else Shapeshift(g,u,target,skill,level);return 1;}return 0;}
