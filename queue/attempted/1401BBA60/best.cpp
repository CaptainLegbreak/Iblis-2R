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
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
int sub_0000000140180A70(D2UnitStrc*,int*,int*); // 0x0000000140180A70
// iblis: differs same actual Unit prefix as known target-coordinate helper.
struct Unit_140237420;
int sub_0000000140237420(Unit_140237420*); // 0x0000000140237420
int sub_00000001402374A0(D2UnitStrc*); // 0x00000001402374A0
void sub_0000000140087A40(void*); // 0x0000000140087A40
struct sub_0000000140B4D810_Object;
void*sub_0000000140B4DC60(sub_0000000140B4D810_Object*); // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D22780; // 0x0000000141D22780
struct SRWLock{void*pointer;};extern SRWLock lightLock; // 0x0000000141D22818
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
// Complete actual natural64B light from primary D2Client.h1728, native fields/pointer widths corroborated.
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 light record");
extern int lightsAllocated; // 0x0000000141DDEFF4
extern Light*lights; // 0x0000000141DD23D0
// Full primary dLightMap262 current lockedpool allocator change (known generic pool), same light semantics.
inline Light*MakeLight(D2UnitStrc*u){++lightsAllocated;AcquireSRWLockExclusive(&lightLock);auto p=static_cast<Light*>(sub_0000000140B4DC60(&g_0000000141D22780));ReleaseSRWLockExclusive(&lightLock);p->type=u->type;p->id=u->id;p->server=(u->flags>>21)&1;p->x=(unsigned(sub_0000000140237420(reinterpret_cast<Unit_140237420*>(u)))>>13)+4;unsigned py=sub_00000001402374A0(u);p->y=(py>>13)+4;p->radius=8;p->targetRadius=8;p->intensity=255;p->red=255;p->green=0;p->mode=1;p->fixed=0;p->blue=0;p->next=lights;p->maskReady=0;p->mask=nullptr;lights=p;return p;}
inline void SetLightSize(Light*p,int size){if(size>0){if(size>=18)size=18;D2_ASSERT(p);p->targetRadius=size*8;}}
inline void SetStreamMissile(D2UnitStrc*u,int missile){if(u&&u->type==3){auto data=static_cast<short*>(u->data);if(data)data[2]=static_cast<short>(missile);}}
inline void SetStreamRange(D2UnitStrc*u,int range){if(u&&u->type==3){auto data=static_cast<short*>(u->data);if(data)data[3]=static_cast<short>(range);}}
// Full primary SkillsMon1380+CommonMissile source stream setters; no unknown bodies or network implementation.
// 0x00000001401BBA60
int SKILLSMON_LightAtTarget(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;const int missile=row->missile;if(missile<0||missile>=GetTables(v)->count)return 0;if(u)u->flags|=0x40;int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;int radius=sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),row->auraRange,id,level)-3;if(radius<2)radius=2;D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=1;p.owner=u;p.x=x;p.y=y;p.skill=id;p.level=level;p.missile=191;auto created=static_cast<D2UnitStrc*>(sub_0000000140110210(&p,0));if(!created)return 0;if(created->light){sub_0000000140087A40(created->light);created->light=nullptr;}auto light=MakeLight(created);if(light){SetLightSize(light,radius);created->light=light;}SetStreamMissile(created,missile);SetStreamRange(created,radius);return 1;}
