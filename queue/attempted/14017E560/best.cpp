#include "D2Assert.h"
struct Skill;struct Unit;struct List{char gap[0x18];Skill*used;};
struct Path{char gap0[0x40];Unit*owner;unsigned flags;int steps,type,previous;char gap58[0x18];Unit*target;char gap78[0x28];int velocity;char gapA4[4];int maxVelocity;char gapAC[0x18];int clearC4;};
struct Unit{int type,cls,id,mode;char gap10[0x28];Path*path;char gap40[0xC];int sequenceFrame,sequenceCopy;char gap54[8];int frame,frameCopy,total;char gap68[0x20];void*stats;char gap90[0x70];List*skills;char gap108[0xB5];unsigned char version;};
struct Row{short id;char gap2[0x18E];int calc0,calc1;char gap198[0x20];int params[8];};
struct Skill{Row*record;Skill*next;int mode;unsigned flags;};
Row*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs actual Skills row id0/calc190/params1B8 projection.
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct Unit_1402817F0;int sub_00000001402817F0(Unit_1402817F0*,Unit_1402817F0*); // 0x1402817F0
struct StatRecord;StatRecord*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014020BB70(void*,int,StatRecord*); // 0x14020BB70
// iblis: differs actual StatList pointer and canonical packed-key/stat-record ABI; same physical inputs.
void sub_0000000140185B70(Unit*,Path*); // 0x140185B70
// Inferred extracted ordinary client CalculatePath wrapper: full primary ChargeFrames call role +all actual UnitRCX/PathRDX flow; opaque, no helper body/clobber claim.
char*Events(); // 0x140244490
void Notify(char*,const bool*); // 0x14006E4A0
struct FrameEvent{Unit*unit;int skill,mode,unused;bool flag;};
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto l=u->skills;return l?l->used:nullptr;}
inline void Frame(Unit*u,int frame){D2_ASSERT(u);int value=static_cast<int>((static_cast<unsigned>(frame)<<8)+static_cast<unsigned char>(u->sequenceFrame));u->sequenceFrame=value;u->sequenceCopy=value;}
__forceinline void Signal(Unit*u,Skill*s,int mode){FrameEvent e{u,s->record->id,mode,-1,false};Notify(Events()+0x288,reinterpret_cast<const bool*>(&e));}
inline int Stat(Unit*u,int stat){auto list=u->stats;if(!list)return 0;auto r=sub_00000001400DD5D0(u->version,stat);if(!r)return 0;return sub_000000014020BB70(list,stat<<16,r);}
inline void Velocity(Path*p,int value){auto owner=p->owner;if(owner){auto l=owner->skills;if(l){auto s=l->used;if(s&&(s->flags&0x1000))return;}}if(value!=p->velocity)p->steps=15;p->velocity=value;p->maxVelocity=value;}
inline const int&Max(const int&a,const int&b){return a<b?b:a;}
inline void SetType(Path*p){p->flags=(p->flags&0xFFF819FFu)|0x1900u;p->type=1;p->clearC4=0;D2_ASSERT(p->previous!=11);D2_ASSERT(p->previous!=8);}
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
__forceinline void Finish(Unit*u,Skill*skill,Row*row){skill->flags=0;u->total=static_cast<int>(static_cast<unsigned>(row->params[0])<<8);Frame(u,row->params[1]);Signal(u,skill,2);}
// Complete primary SkillsMon.cpp227; actual modern threshold-crossing guards, duplicated frame publication and local event state retained.
// 0x14017E560
int sub_000000014017E560(Unit*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;auto skill=Used(u);if(!skill)return 0;int before=u->frameCopy>>8;if(before>row->params[3])return 0;D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return 0;auto target=path->target;if(target&&sub_00000001402817F0(reinterpret_cast<Unit_1402817F0*>(target),reinterpret_cast<Unit_1402817F0*>(u))<=1){Finish(u,skill,row);return 1;}if(skill->flags&2){Finish(u,skill,row);return 1;}int frame=u->frameCopy>>8;if(frame<row->params[2]&&(u->frame>>8)>=row->params[2]){int velocity=static_cast<int>(static_cast<unsigned>(sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),row->calc0,id,level))<<8);velocity=Max(0x100,velocity);int rate=Stat(u,67);Velocity(path,ApplyRatio_293A70(velocity,rate,100));SetType(path);sub_0000000140185B70(u,path);skill->flags=1;Signal(u,skill,1);return 1;}if(frame<row->params[3]&&(u->frame>>8)>=row->params[3]){u->total=static_cast<int>(static_cast<unsigned>(row->params[4])<<8);Frame(u,row->params[5]);}return 1;}

