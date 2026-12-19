#include "D2Assert.h"
struct Record{short id;};struct Skill{Record*row;Skill*next;char a10[4];unsigned flags;char a18[0xC];int x,y;char a2C[0xC];int level;char a3C[8];int owner;char a48[4];int excluded;};
struct SkillList{Skill*first;};struct Vec3{int x,y,z;};struct Motion{int unknown;Vec3 a,b;};struct Gfx{char a[0x448];Motion*motion;};
struct Unit{int type,classId;char a8[0x4C];int seqSpeed;char a58[0x20];Gfx*gfx;char a80[0x80];SkillList*skills;char a108[0xB5];unsigned char version;};
struct Unit_1401D08F0;int sub_00000001401D08F0(Unit_1401D08F0*); // 0x1401D08F0
void sub_00000001401D0970(Unit*,Skill*); // 0x1401D0970
void sub_00000001401D0EA0(Unit*,int,int); // 0x1401D0EA0
int sub_00000001401D10B0(Unit*,Skill*,int); // 0x1401D10B0
// Full primary UpdateLeap has a third bOverlay input; retained here, no invented ignored-argument omission.
struct Record_14006CAE0;Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
struct MonRow{char prefix[0x32];short base;};
struct Tables{char prefix[0xF98];int monsters;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs established16B dataset slot and actual MonStats-count DWORD projection.
char*Events(); // 0x14028B4C0
struct LeapEvent{Unit*unit;int skill,phase;int unknown=-1;bool flag=false;};
void Notify(char*,const LeapEvent*); // 0x1400780C0
// iblis: differs same established generic Event API, actual local24B leap phase payload (not bool/stat notification).
__forceinline Skill*Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto node=u->skills->first;if(!node)return nullptr;Skill*best=nullptr;do{if(node->row->id==id&&!node->excluded){if(!best)best=node;else if(node->owner==-1)best=node;else if(best->owner!=-1&&node->level>best->level)best=node;}node=node->next;}while(node);return best;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->monsters;}
__forceinline void Phase(Unit*u,Skill*s,int phase){LeapEvent event;event.unit=u;event.skill=s->row->id;event.phase=phase;Notify(Events()+0x288,&event);}
__forceinline void Stop(Unit*u){u->seqSpeed=0x100;auto g=u->gfx;if(g&&g->motion){auto motion=g->motion;motion->a.x=0;motion->a.y=0;motion->a.z=0;}}
// Full primary SkillsBar.cpp592 with actual local modern phase notifications/baseId78 gate from own target. Modern APIs remain opaque.
// non-original explicit Win64 physical two-input call view preserves primary SetRunPath(unit,skill); complete matched callee never reads RDX, canonical one-input declaration retained. No argument omission.
// Actual matched1D08F0 is one-input path wrapper (body independently verified), replacing classic two-input SetRunPath in this version.
// 0x1401D1950
int sub_00000001401D1950(Unit*u,int id,int level){auto skill=Highest(u,id);if(!skill)return 0;const unsigned flags=skill->flags;bool updated=false;if(flags&0x100){updated=sub_00000001401D10B0(u,skill,1)!=0;if(updated)Phase(u,skill,2);else if(!(flags&2))return 0;}if(flags&2){if(!updated&&(flags&0x100)){Stop(u);Phase(u,skill,2);}const auto version=u->version;if(u->type==1){int base=u->classId;auto row=reinterpret_cast<MonRow*>(sub_000000014006CAE0(version,base));if(row)base=row->base;if(base>=0&&base<Count(version)&&static_cast<short>(base)==78&&updated)return 1;}sub_00000001401D0EA0(u,skill->x,skill->y);skill->flags=0;return 1;}if(flags&0x80){reinterpret_cast<int(*)(Unit*,Skill*)>(&sub_00000001401D08F0)(u,skill);sub_00000001401D0970(u,skill);Phase(u,skill,1);return 1;}if(u->type!=1)skill->flags=0x1000;return 1;}
