#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known modern local CreateClientMissile API, observed second zero input preserved.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
struct Find{Unit*first;unsigned best;Unit*second;unsigned argA,argB;int count;};
struct Object_00000001401B8EC0;struct Item_00000001401B8EC0;
int sub_00000001401B8EC0(Object_00000001401B8EC0*,Item_00000001401B8EC0*); // 0x1401B8EC0
void sub_00000001401B82C0(Unit*,int,int,int,int,int(*)(Object_00000001401B8EC0*,Item_00000001401B8EC0*),Find*,int); // 0x1401B82C0
// iblis: differs Same actual public ScanArea eight-slot ABI; typed40B Find context and two-pointer callback1B8EC0 are independently proven by full ordinary primarySkills1027 and matched callback. Older Search callback private projection differs; physical int flags retained. DECLARATION ONLY; no protected implementation inspected/reconstructed/included/executed.
Unit*sub_000000014006DD30(int,int); // 0x14006DD30
// Protected CUNIT_FindClientUnit ordinary publicAPI declarationONLY, actual twoGUID/type slots retained.
__forceinline Unit*Scan(Unit*u,int x,int y,int range,unsigned flags,unsigned guid,int*out){Find f={nullptr,~0u,nullptr,guid,guid,0};if(!flags)flags=0x583;sub_00000001401B82C0(u,x,y,range,flags|0xA280,sub_00000001401B8EC0,&f,0);if(!f.first)f.first=f.second;if(out)*out=f.count;return f.first;}
Unit*sub_0000000140073B10(int); // 0x140073B10
extern int g_PlayerIndex; // 0x141EBE5EC
// Protected ordinary CUNIT local-player publicAPI DECLARATION ONLY, no implementation inspected or reconstructed.
// non-original ordinary nullable field-address getter for actual missile targetX30; same current source setter effects.
__forceinline int Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
__forceinline void TargetX(Unit*u,int value){auto p=TargetXValue(u);if(p)*p=value;}
// Full nullable source Unit GUID getter, unsigned sentinel preserves actual all-ones bits.
__forceinline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
// Full primary SkillsAma.cpp121. Modern local-player early successfulno-op guard retained, all source calculations and scan8inputs preserved.
// 0x1401F8A70
int sub_00000001401F8A70(Unit*u,int id,int level){if(u!=sub_0000000140073B10(g_PlayerIndex))return 1;auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=Count(v))return 0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;int range=Evaluate(v,u,row->calc0,id,level);auto destination=Scan(u,X(target),Y(target),range,3,Guid(target),nullptr);if(!destination)return 0;int targetX=Evaluate(v,u,row->calc1,id,level);D2MissileStrc p={};p.flags=0x20;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(target);p.skill=id;p.level=level;p.missile=missile;p.targetX=X(destination);p.targetY=Y(destination);auto created=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));if(created)TargetX(created,targetX);return 1;}
