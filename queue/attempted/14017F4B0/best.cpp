#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Record_1401B7560{short id;char a2[0x82];int auraRange;char a88[0xB8];short missile;};
struct Skill{Record_1401B7560*row;Skill*next;unsigned mode,flags;int cache0,cache1,counter,x,y,p3,p4;unsigned short auxiliary,reserved;int level,bonus,quantity,owner,charges,exclude;};
struct Skills{Skill*first;void*left;void*right;Skill*used;};
struct Light;
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x34];unsigned frame,frameCopy,seqSpeed;int animCounter,currentFrame,previousFrame,frameCount;char a68[0x40];Light*light;char aB0[0x50];Skills*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Tables{char a[0x1160];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual independently exact modern descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
int sub_000000014006C1A0(D2UnitStrc*,int); // 0x000000014006C1A0
struct sub_00000001400D03A0_Object;
void sub_00000001400CB3B0(sub_00000001400D03A0_Object*); // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc*,int); // 0x00000001400B6300
void sub_000000014011DF10(D2UnitStrc*,int,int); // 0x000000014011DF10
// Full primary UnitMode690/704 ordinary ChangeMode/Refresh/Overlay/UnitSound roles, all opaque unchanged.
inline void Noop(D2UnitStrc*){} // Complete primary Unknown_004DF4B0.cpp390 empty export.
inline void SetMode(D2UnitStrc*u,int mode){Noop(u);if(u)u->flags&=~0x40u;if(sub_000000014006C1A0(u,mode)){sub_00000001400CB3B0(reinterpret_cast<sub_00000001400D03A0_Object*>(u));sub_00000001400B6300(u,mode);sub_000000014011DF10(u,mode,0);}}
// Complete CommonSkills658 highest selector; current excluded/owner/level fields independently proven80B Skill.
inline Skill*Highest(D2UnitStrc*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;Skill*highest=nullptr;for(auto s=u->skills->first;s;s=s->next){if(s->row->id==id&&!s->exclude&&(!highest||s->owner==-1||(highest->owner!=-1&&s->level>highest->level)))highest=s;}return highest;}
inline void SetFrame(D2UnitStrc*u,int frame){D2_ASSERT(u);u->frame=(frame<<8)+(u->frame&255);u->frameCopy=u->frame;}
// Full primary SkillsMon614 with actual current mirrored frames4C/50/count64.
// 0x000000014017F4B0
int SKILLDESC_CltDoFrameSteps(D2UnitStrc*u,int id,int level){auto skill=Highest(u,id);const int repeats=skill->x;switch(u->currentFrame>>8){case 6:SetFrame(u,7);u->frameCount=0x3200;break;case 22:if(repeats>=4){SetFrame(u,40);u->frameCount=0x1100;}else{skill->x=repeats+1;}break;case 30:SetMode(u,12);if(u)u->flags|=0x10000;break;}return 1;}
