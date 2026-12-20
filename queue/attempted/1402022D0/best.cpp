#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0x48];void*stats;char a90[0x94];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char a28[0x5C];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x78];int paramTwo;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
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
// iblis: differs same actual Unit view as canonical Unit.
int sub_0000000140200F70(D2UnitStrc*,int,int); // 0x0000000140200F70
unsigned sub_000000014027D780(D2UnitStrc*); // 0x000000014027D780
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
// Existing legacy Room label retained, actual target Unit proved by independent exact callers. Opaque API, no downstream body work.
inline D2UnitStrc*Target(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
extern const int gaRingTargetX[64];extern const int gaRingTargetY[64];
// Non-original Win64 pointer-value projection of the observed optional targetX member; both actual data-null and adjusted-address-null guards retained, no extra reads.
inline int*TargetXPointer(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+0x30);}return nullptr;}
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetXPointer(u);if(p)*p=value;}
// Non-original widened seed-result storage: low32 is used for each LCG multiply, high remains within32bits; preserves the full returned64-bit value between calls without changing any generated random number.
// Full primary Unknown_004F1430.cpp564/592, current initializer3 and dataset-aware ParamTwo. Same valid source count preconditions; no manufactured count guard.
inline void CreateRing2(D2UnitStrc*u,int missile,int x,int y,int level,int count,unsigned seed,int id){unsigned low=seed;unsigned long long high=666;D2MissileStrc p;memset(&p,0,sizeof(p));p.x=x;p.y=y;p.owner=u;p.missile=missile;p.flags=3;p.skill=id;p.level=level;p.initializer=3;const auto version=Version(u);for(int i=0;i<64;i+=count){p.targetX=gaRingTargetX[i];p.targetY=gaRingTargetY[i];unsigned long long next=high+0x6AC690C5ull*low;high=next>>32;low=unsigned(next);p.initArg=low;auto created=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));auto record=sub_000000014006CD90(version,id);int value=record?record->paramTwo:0;SetTargetX(created,value+1);}}
// 0x00000001402022D0
int SKILLS_CltMissileRing2(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;const int missile=sub_0000000140200DF0(u,id);if(missile<0)return 0;auto target=Target(u);if(!target)return 0;int count=sub_0000000140200F70(u,id,level);if(count<=0)count=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->auraRange,id,level);unsigned seed=sub_000000014027D780(u);const int x=X(target),y=Y(target);CreateRing2(u,missile,x,y,level,count,seed,id);return 1;}
extern const int gaRingTargetY[64] = { // 0x000000014171C600
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
};
extern const int gaRingTargetX[64] = { // 0x000000014171C2D0
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
};





