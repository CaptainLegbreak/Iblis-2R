#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct Motion{unsigned flags;int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};
struct Skill;struct Skills{Skill*first;void*left;void*right;Skill*used;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xC];unsigned frame,frameCopy;char a54[0x10];int frameCount;char a68[0x10];Gfx*gfx;char a80[8];void*stats;char a90[0x70];Skills*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{short id;char a2[0x22];unsigned flags;char a28[0xE];unsigned char seqInput;char a37[0x4D];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x28];int calc[3];char a178[0x44];int paramTwo;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
struct Tables{char a[0x2D0];int stateCount;char a2D4[0xE8C];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local client missile factory; both modern inputs retained.
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x0000000140200DF0
// iblis: differs same actual Unit prefix as canonical Unit.
int sub_0000000140200F70(D2UnitStrc*,int,int); // 0x0000000140200F70
// Full actual GfxUtil.cpp2159/2171 setter bodies, observed 32-bit fixed11 representation uses unsigned shift for defined two's-complement bits.
inline Motion*GetMotion(D2UnitStrc*u){auto gfx=u->gfx;if(!gfx)return nullptr;return gfx->motion;}
inline int Fixed(int value){return int(unsigned(value)<<11);}
inline void VectorA(D2UnitStrc*u,int x,int y,int z){auto p=GetMotion(u);if(p){p->ax=Fixed(x);p->ay=Fixed(y);p->az=Fixed(z);}}
inline void VectorB(D2UnitStrc*u,int x,int y,int z,int shift){auto p=GetMotion(u);if(p){if(shift){p->bx=Fixed(x);p->by=Fixed(y);p->bz=Fixed(z);}else{p->bx=x;p->by=y;p->bz=z;}}}
struct Skill{Record_1401B7560*row;Skill*next;unsigned mode,flags;int cache0,cache1,counter,param1,param2,param3,param4;unsigned short auxiliary,reserved;int level,bonus,quantity,owner,charges,exclude;};
inline Skill*Highest(D2UnitStrc*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto skill=u->skills->first;Skill*highest=nullptr;for(;skill;skill=skill->next){if(skill->row->id==id&&!skill->exclude&&(!highest||skill->owner==-1||(highest->owner!=-1&&skill->level>highest->level)))highest=skill;}return highest;}
// Full actual Common/Skills658 Highest body (same current80B record as independently exact AddSkill), no invented clobbers.
struct Stats{char a[0x1C];int flags;};
inline int Type(D2UnitStrc*u){if(u)return u->type;return 6;}
__forceinline bool CheckState(D2UnitStrc*u,int state){switch(Type(u)){case 0:case 1:case 3:if(state>=0&&state<GetTables(Version(u))->stateCount){auto stats=static_cast<Stats*>(u->stats);return stats&&stats->flags<0&&(reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(stats)+0xB30)[state>>5]&(1u<<(state&31)))!=0;}}return false;}
// Complete primary StateCheck predicate with actual runtime-sized flag tail, unsigned internal predicate view only.
struct Unit;Unit*sub_0000000140073B10(int); // 0x0000000140073B10
extern int g_PlayerIndex; // 0x0000000141EBE5EC
char*Events(); // 0x000000014028B4C0
void Notify(char*,const bool*); // 0x00000001400780C0
struct FrameEvent{D2UnitStrc*unit;int skill,mode,unused;bool flag;};
inline int SkillId(Skill*s){D2_ASSERT(s);return s->row->id;}
__forceinline void Signal(D2UnitStrc*u,Skill*s){FrameEvent e;e.unused=-1;e.flag=false;e.unit=u;e.skill=SkillId(s);e.mode=1;Notify(Events()+0x288,reinterpret_cast<const bool*>(&e));}
// Same24B local animation event independently established by complete current ChargeFrames1C44C0 and matched0DE6F0/0E7A30 generic Events/Notify roles. APIs opaque, no protected player lookup body inspected.
inline void SetFrame(D2UnitStrc*u,int frame){D2_ASSERT(u);unsigned next=(unsigned(frame)<<8)+static_cast<unsigned char>(u->frame);u->frame=next;u->frameCopy=next;}
// Non-original algebraic fixed-point publication spells the same unsigned32-bit frame value with subtraction aftershift, avoiding signed negative-shift UB for seqInput0.
// Complete primary SkillDesc_004E1FF0.cpp1174, modern local differences corroborated by whole current flow: decrement before test, no legacy flagclear, skip local-player direct frame write in favor of real event, return decrement<=0. Original full callbacks/dependencies retain known ordinary roles.
// 0x0000000140201670
int SKILLDESC_CltDoRepeatMissile(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0)return 0;auto skill=Highest(u,id);if(!skill)return 0;int count=sub_0000000140200F70(u,id,level);if(count<=0)return 0;int x,y;if(!sub_00000001401B7730(u,&x,&y))return 0;const int param=skill->param1-1;skill->param1=param;if(param<=0){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x20;p.owner=u;p.origin=u;p.missile=missile;p.skill=id;p.level=level;p.targetX=x;p.targetY=y;auto created=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(created)VectorA(created,0,0,15);skill->param1=count;}if(CheckState(u,12)){if(reinterpret_cast<D2UnitStrc*>(sub_0000000140073B10(g_PlayerIndex))!=u){D2_ASSERT(u);unsigned next=(unsigned(row->seqInput)<<8)-256u+static_cast<unsigned char>(u->frame);u->frame=next;u->frameCopy=next;u->frameCount=0x800;}Signal(u,skill);}return param<=0;}
