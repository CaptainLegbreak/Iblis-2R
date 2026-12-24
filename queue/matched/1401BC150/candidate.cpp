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
struct Tables{char a[0x1128];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual independently exact modern descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
int sub_00000001401B4790(D2UnitStrc*,int); // 0x00000001401B4790
// iblis: differs same actual Unit prefix as canonical Unit.
// Complete primary SkillDesc_004E1FF0.cpp1671 with actual source-known152B request and two input local factory.
// 0x00000001401BC150
int SKILLDESC_CltDoParamMissile(D2UnitStrc*u,int id,int level){auto v=Version(u);if(!sub_0000000140067390(v,id))return 0;const int missile=sub_00000001401B4790(u,id);if(missile<0||missile>=GetTables(v)->count)return 0;auto skill=Used(u);if(!skill)return 0;D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x2001;p.owner=u;p.skill=id;p.level=level;p.missile=missile;p.x=skill->x;p.y=skill->y;sub_0000000140110210(&p,0);skill->x=0;skill->y=0;return 1;}
